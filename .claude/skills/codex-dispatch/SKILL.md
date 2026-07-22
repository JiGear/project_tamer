---
name: codex-dispatch
description: How to drive Codex workers from Claude via the openai codex plugin companion CLI — path resolution, task dispatch with model/effort, background jobs, polling, resume, review commands, result parsing. Reference for the orchestrator and milestone coordinators; not user-invocable.
---

# codex-dispatch — Companion CLI Reference

Codex workers are processes, not Claude subagents. Drive them with the
companion CLI from the installed `codex@openai-codex` plugin.

## Resolve the companion path (version changes on plugin update)

```powershell
$inst = Get-Content "$env:USERPROFILE\.claude\plugins\installed_plugins.json" | ConvertFrom-Json
$root = $inst.plugins.'codex@openai-codex'[0].installPath
$companion = Join-Path $root 'scripts\codex-companion.mjs'
```

## Isolated CODEX_HOME — keeps Codex Desktop clean (upstream #282/#382)

The plugin writes every "Codex Companion Task" thread into `CODEX_HOME`'s
state DB (`state_5.sqlite`). Left at the default `~/.codex`, harness
dispatches flood the owner's Codex Desktop history feed
(openai/codex-plugin-cc #282) and race on shared state across projects
(#382). This project therefore pins the companion to a PRIVATE home:
`.claude/settings.json` sets `env.CODEX_HOME =
C:\Users\wlghd\.codex-companions\project_Tamer`, which every session's
tool-spawned broker inherits (the plugin honors `process.env.CODEX_HOME`).
The isolated home is strictly PER-PROJECT — never reuse another project's.

- **Setup / repair (Windows, no admin):**
  `pwsh -NoProfile -File C:\develop\project_Tamer\scripts\agents\companion-home.ps1`
  — idempotently builds the home: `auth.json` + `config.toml` HARDLINKED
  to the real `~/.codex` (shared login/models, same volume),
  `bin`/`.sandbox`/`.sandbox-bin` JUNCTIONED, state kept local. Run once
  per machine; re-run after a codex auth refresh if dispatches start
  failing auth (it relinks to the current inode — file symlinks need
  admin, so hardlinks are used and can desync on an atomic token rewrite).
- **Verify isolation (marker probe):** dispatch a trivial read-only task
  containing a unique token, then `findstr /M /C:<token>` the isolated vs
  real `state_5.sqlite*` — it must hit the isolated DB and MISS `~/.codex`.
- **Do NOT** repoint `CODEX_HOME` back at `~/.codex` — that reintroduces
  the flood and the #382 race. The upstream fix (plugin-owned home) is
  tracked in #282.

## Dispatch a task

```powershell
node $companion task --cwd <worktree> --write `
  --model <slug> --effort <none|minimal|low|medium|high|xhigh> `
  --prompt-file <spec.md> --json
```

- ALWAYS pass `--model` and `--effort` explicitly (omitting them falls back to
  the user's global default, which is NOT the role you want).
- `--write` = workspace-write sandbox; omit for read-only work. Network is
  blocked inside the sandbox; this repo's gates need none.
- `--prompt-file` avoids shell-quoting problems; write the prompt to a temp
  file first. Positional prompt text also works for short prompts.
- Output: stdout is the JSON payload `{status, threadId, rawOutput,
  touchedFiles, reasoningSummary}`. stderr may contain a harmless node
  DEP0190 deprecation warning — ignore it, parse stdout only.
- `status` 0 means the Codex turn completed, NOT that the work is correct.
  Always run the gates yourself.

## Long runs

- **From the main orchestrator loop:** run the command with
  `run_in_background: true` and wait for the completion notification. No
  polling.
- **From inside a subagent (10-minute foreground limit):** use the companion's
  own job system:
  ```powershell
  node $companion task --background --cwd <worktree> ... --json   # → jobId
  node $companion status <jobId> --cwd <worktree> --wait --timeout-ms 540000 --json
  # repeat status --wait until status is completed/failed/cancelled
  node $companion result <jobId> --cwd <worktree> --json
  ```
- Cancel with `node $companion cancel <jobId> --cwd <worktree>`.

## Continue a thread (correction loop)

```powershell
node $companion task --cwd <worktree> --resume-last --write `
  --model <slug> --effort <effort> --json "<failure evidence + fix instruction>"
```

`--resume-last` resumes the workspace's LATEST task thread — NOT "the dev
thread". If a review or any other task ran in that worktree since the last dev
attempt, resume-last picks that one instead; a read-only review thread then
reports "filesystem policy is read-only" and applies nothing. There is no
resume-by-thread-id. Use `--resume-last` only when the dev attempt really is
the most recent task in that workspace; otherwise dispatch `--fresh` with a
self-contained prompt that tells the writer to read the current working-tree
state (`git status --porcelain`, `git diff <base>`) instead of assuming thread
continuity. Model/effort may be raised on resume (escalation keeps thread
context).

## Reviews

Prescribed transport (A-0003): a fresh read-only `task` at explicit
model/effort — `task --model gpt-5.6-sol --effort high --fresh` without
`--write` — because `adversarial-review` accepts `--model` but has NO
`--effort` plumbing: unknown flags silently fall through into focus text and
effort drops to the config default. The subcommands below remain usable for
quick structured-diff reviews at default effort only:

```powershell
node $companion adversarial-review --cwd <worktree> --scope working-tree --model <slug> --json "<focus>"
node $companion review --cwd <worktree> --json      # built-in reviewer, no focus text
```

Both are read-only and return structured findings. Codex workers cannot run
the test gate themselves (`spawn EPERM` — sandbox blocks process spawn);
the coordinator's out-of-sandbox gate is the only one that counts.

## Known Windows write bug (upstream) — REQUIRED handling

On this machine, codex's `apply_patch` editor tool fails with
`Failed to write file <path>` under the Windows sandbox (known upstream bugs:
openai/codex #30712, #29072, #30009 — sandbox setup helper/ACL failures).
Shell writes inside the workspace still work. Therefore:

- Every WRITE-stage prompt (design/dev) MUST include this clause:
  "If your file editing tool fails with 'Failed to write file' (known
  codex-on-Windows bug), write the file with PowerShell instead:
  `Set-Content -LiteralPath <path> -Value @'...'@` (single-quoted
  here-string, closing `'@` at column 0). Keep and report the list of files
  you wrote."
- Because shell-written files do not appear in `touchedFiles`, verify owned
  paths from `git -C <worktree> status --porcelain` instead. `touchedFiles`
  is advisory only.

## Raw `codex exec` (fallback transport)

If you must call `codex exec` directly, ALWAYS close stdin or it hangs
forever "Reading additional input from stdin...":

```powershell
$null | codex exec -C <dir> --sandbox workspace-write -m <slug> `
  -c model_reasoning_effort=<effort> --skip-git-repo-check "<prompt>"
```

## Runtime lifecycle (broker per workspace)

The companion keeps ONE broker + codex app-server per workspace (keyed by
cwd hash) for reuse — this is why second calls are fast. The plugin's
SessionEnd hook tears down only the Claude session's own cwd broker;
**worktree brokers are the harness's responsibility** (upstream
codex-plugin-cc #382: cwd-hash lookup misses non-session cwds, orphaning
brokers even on graceful quit). Rules:

- Coordinators shut down their worktree runtime before reporting;
  orchestrator cleanup runs it again before `git worktree remove`:
  `node C:\develop\project_Tamer\scripts\agents\shutdown-companion.mjs <workspace>`
  (graceful `broker/shutdown` RPC → tree-kill fallback → state cleanup).
- `--all` exists but also kills LIVE session brokers — use only when no
  Claude session with the plugin is active.
- Parallel app-servers race on shared CODEX_HOME global state (#382); the
  per-project isolated CODEX_HOME (above) removes the cross-project
  component. Within one project it held for a 2-way parallel run; if
  parallel dispatches flake with crossed sessions or
  `.codex-global-state.json.tmp-*` orphans, serialize dispatch.

## Operational gotchas (learned in the e2e run)

- `task` and `adversarial-review` have NO `--help`: unknown flags become
  prompt/focus text and burn a real Codex turn. Never probe with `--help`,
  and ALWAYS pass `--cwd` (otherwise the thread runs in your shell's cwd).
- `result <jobId> --json` nests under `job`/`storedJob` with no top-level
  rawOutput — never rely on job results for verification; use git + gates.
- When a worktree's base predates a plan amendment, the amended plan file is
  absent there: inject the current owned-paths contract into the review
  focus text explicitly.
- Never blanket-kill codex processes (it severs remote-control sessions and
  corrupts thread rollouts). Use `cancel <jobId> --cwd <ws>`; if the ledger
  wedges on "running", patch the job JSON under the state dir and prefer
  `--fresh` over resume afterward.

## Job ledger

State/logs live under `%TEMP%\codex-companion\<workspace-slug>\` (or
`$CLAUDE_PLUGIN_DATA` when set) — never inside the repository. `status --cwd
<worktree> --json` lists recent jobs; each job records threadId/turnId and a
log file for evidence.
