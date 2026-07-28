#!/usr/bin/env node
// Read-only environment preflight. It never prints secret values or contacts APIs.

import fs from 'node:fs/promises';
import path from 'node:path';
import process from 'node:process';
import { fileURLToPath } from 'node:url';

const here = path.dirname(fileURLToPath(import.meta.url));
const repoRoot = path.resolve(here, '../..');
const configPath = path.join(here, 'runner.config.json');
const checks = [];

async function exists(target) { return fs.access(target).then(() => true).catch(() => false); }
function add(id, label, required, ok, detail) { checks.push({ id, label, required, status: ok ? 'ready' : required ? 'blocked' : 'optional', detail }); }

let config = null;
if (await exists(configPath)) {
  try { config = JSON.parse(await fs.readFile(configPath, 'utf8')); add('runner-config', 'runner.config.json', true, true, configPath); }
  catch { add('runner-config', 'runner.config.json', true, false, 'invalid JSON'); }
} else add('runner-config', 'runner.config.json', true, false, 'copy runner.config.example.json and fill local paths');

const tripoEnv = path.join(repoRoot, 'tools', 'asset-gen', '.env');
add('tripo-key-file', 'Tripo key file', false, await exists(tripoEnv), 'presence only; key is never read or printed');
for (const [id, label, field] of [['blender', 'Blender executable', 'blenderExe'], ['ue-commandlet', 'UnrealEditor-Cmd executable', 'ueEditorExe'], ['uproject', 'Unreal project', 'uproject']]) {
  const value = config?.[field];
  add(id, label, field !== 'blenderExe', Boolean(value) && await exists(value), value || 'not configured');
}
const niagaraRoot = config?.niagaraExamplesRoot || path.join(repoRoot, 'Unreal', 'Content', 'NiagaraExamples');
add('niagara-examples', 'Niagara Examples Pack imported', false, await exists(niagaraRoot), niagaraRoot);
add('tripo-approval', 'Tripo credit approval', false, false, 'per asset: runner stops at awaiting-tripo-approval until --approve-tripo');

const blocked = checks.filter((check) => check.status === 'blocked');
for (const check of checks) console.log(`${check.status.toUpperCase()}\t${check.id}\t${check.detail}`);
console.log(`SUMMARY\t${blocked.length} required blocker(s)`);
process.exitCode = blocked.length ? 2 : 0;
