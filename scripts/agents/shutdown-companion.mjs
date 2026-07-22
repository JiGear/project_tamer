#!/usr/bin/env node
// Gracefully shut down codex-companion brokers (per-workspace app-servers).
//
// Why: the codex plugin keeps one broker + codex app-server per workspace
// (worktree). Its SessionEnd hook only tears down the broker for the Claude
// session's own cwd, so worktree brokers linger, hold the worktree as CWD,
// and block directory removal (harness F6; upstream codex-plugin-cc #382).
//
// Usage:
//   node shutdown-companion.mjs <workspace-path> [...more]
//   node shutdown-companion.mjs --all        # every companion state dir (careful:
//                                            # also hits live session brokers)
// Exit: 0 all targeted brokers down or none found; 1 something survived.

import fs from "node:fs";
import net from "node:net";
import os from "node:os";
import path from "node:path";
import { spawnSync } from "node:child_process";

function stateRoots() {
  const roots = new Set([path.join(os.tmpdir(), "codex-companion")]);
  if (process.env.CLAUDE_PLUGIN_DATA) {
    roots.add(path.join(process.env.CLAUDE_PLUGIN_DATA, "state"));
  }
  const dataRoot = path.join(os.homedir(), ".claude", "plugins", "data");
  if (fs.existsSync(dataRoot)) {
    for (const entry of fs.readdirSync(dataRoot)) {
      const s = path.join(dataRoot, entry, "state");
      if (fs.existsSync(s)) roots.add(s);
    }
  }
  return [...roots];
}

// Mirrors the plugin's state.mjs slug derivation (basename, sanitized).
function slugFor(workspacePath) {
  const base = path.basename(path.resolve(workspacePath)) || "workspace";
  return base.replace(/[^a-zA-Z0-9._-]+/g, "-").replace(/^-+|-+$/g, "") || "workspace";
}

function findStateDirs(args) {
  const dirs = [];
  for (const root of stateRoots()) {
    if (!fs.existsSync(root)) continue;
    for (const name of fs.readdirSync(root)) {
      const dir = path.join(root, name);
      let isDir = false;
      try { isDir = fs.statSync(dir).isDirectory(); } catch { continue; }
      if (!isDir) continue;
      if (args.all || args.slugs.some((slug) => name.startsWith(`${slug}-`))) {
        dirs.push(dir);
      }
    }
  }
  return dirs;
}

function pipePath(endpoint) {
  if (endpoint.startsWith("pipe:")) return endpoint.slice("pipe:".length);
  if (endpoint.startsWith("unix://")) return endpoint.slice("unix://".length);
  return endpoint;
}

function rpcShutdown(endpoint, timeoutMs = 3000) {
  return new Promise((resolve) => {
    let settled = false;
    const finish = (ok) => {
      if (!settled) { settled = true; resolve(ok); }
    };
    let socket;
    try {
      socket = net.createConnection({ path: pipePath(endpoint) });
    } catch {
      finish(false);
      return;
    }
    const timer = setTimeout(() => { socket.destroy(); finish(false); }, timeoutMs);
    socket.setEncoding("utf8");
    socket.on("connect", () => {
      socket.write(`${JSON.stringify({ id: 1, method: "broker/shutdown", params: {} })}\n`);
    });
    socket.on("data", () => { clearTimeout(timer); socket.end(); finish(true); });
    socket.on("error", () => { clearTimeout(timer); finish(false); });
    socket.on("close", () => { clearTimeout(timer); finish(settled); });
  });
}

function pidAlive(pid) {
  if (!Number.isFinite(pid)) return false;
  try { process.kill(pid, 0); return true; } catch { return false; }
}

async function waitPidExit(pid, timeoutMs) {
  const start = Date.now();
  while (Date.now() - start < timeoutMs) {
    if (!pidAlive(pid)) return true;
    await new Promise((r) => setTimeout(r, 200));
  }
  return !pidAlive(pid);
}

function killTree(pid) {
  if (!Number.isFinite(pid)) return;
  if (process.platform === "win32") {
    spawnSync("taskkill", ["/PID", String(pid), "/T", "/F"], { stdio: "ignore" });
  } else {
    try { process.kill(pid, "SIGKILL"); } catch { /* already gone */ }
  }
}

async function shutdownStateDir(dir) {
  const brokerFile = path.join(dir, "broker.json");
  if (!fs.existsSync(brokerFile)) return { dir, status: "no-broker" };

  let session;
  try {
    session = JSON.parse(fs.readFileSync(brokerFile, "utf8"));
  } catch {
    try { fs.unlinkSync(brokerFile); } catch { /* best effort */ }
    return { dir, status: "corrupt-broker.json-removed" };
  }

  const pid = Number.isFinite(session.pid) ? session.pid : null;
  const graceful = session.endpoint ? await rpcShutdown(session.endpoint) : false;
  let exited = pid == null ? true : await waitPidExit(pid, graceful ? 5000 : 1500);
  if (!exited) {
    killTree(pid);
    exited = await waitPidExit(pid, 3000);
  }

  try { fs.unlinkSync(brokerFile); } catch { /* best effort */ }
  for (const f of [session.pidFile, session.logFile]) {
    if (f && fs.existsSync(f)) { try { fs.unlinkSync(f); } catch { /* best effort */ } }
  }
  if (session.sessionDir && fs.existsSync(session.sessionDir)) {
    try { fs.rmSync(session.sessionDir, { recursive: true, force: true }); } catch { /* best effort */ }
  }

  return { dir, pid, status: exited ? (graceful ? "graceful" : "killed") : "STILL-ALIVE" };
}

async function main() {
  const argv = process.argv.slice(2);
  if (argv.length === 0) {
    console.error("usage: shutdown-companion.mjs --all | <workspace-path> [...]");
    process.exitCode = 2;
    return;
  }
  const args = argv.includes("--all")
    ? { all: true, slugs: [] }
    : { all: false, slugs: argv.map(slugFor) };

  const dirs = findStateDirs(args);
  if (dirs.length === 0) {
    console.log("no companion state dirs matched");
    return;
  }

  let failed = 0;
  for (const dir of dirs) {
    const result = await shutdownStateDir(dir);
    if (result.status === "STILL-ALIVE") failed += 1;
    console.log(`${path.basename(result.dir)}: ${result.status}${result.pid ? ` (pid ${result.pid})` : ""}`);
  }
  if (failed > 0) process.exitCode = 1;
}

await main();
