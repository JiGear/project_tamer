#!/usr/bin/env node

import fs from 'node:fs/promises';
import path from 'node:path';
import process from 'node:process';
import { fileURLToPath } from 'node:url';

const DEFAULT_BASE = 'https://openapi.tripo3d.ai/v3';
const DEFAULT_MAX_CREDITS = 100;
const POLL_MS = Number(process.env.TRIPO_POLL_MS || 2_000);
const TIMEOUT_MS = Number(process.env.TRIPO_TIMEOUT_MS || 15 * 60_000);
const SCRIPT_DIR = path.dirname(fileURLToPath(import.meta.url));
const ENV_PATH = path.resolve(SCRIPT_DIR, '..', 'asset-gen', 'Tripo.env');

function fail(message) { throw new Error(message); }
function baseUrl() { return (process.env.TRIPO_API_BASE || DEFAULT_BASE).replace(/\/$/, ''); }
function authHeaders(json = false) {
  const key = process.env.TRIPO_API_KEY;
  if (!key) fail(`Missing TRIPO_API_KEY. Put it in ${ENV_PATH} or the process environment.`);
  return { Authorization: `Bearer ${key}`, ...(json ? { 'Content-Type': 'application/json' } : {}) };
}

async function loadEnv() {
  try {
    for (const raw of (await fs.readFile(ENV_PATH, 'utf8')).split(/\r?\n/)) {
      const match = raw.trim().match(/^(?:export\s+)?([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(.*)$/);
      if (!match || raw.trim().startsWith('#')) continue;
      let value = match[2].trim();
      if ((value.startsWith('"') && value.endsWith('"')) || (value.startsWith("'") && value.endsWith("'"))) value = value.slice(1, -1);
      else value = value.replace(/\s+#.*$/, '').trim();
      if (process.env[match[1]] === undefined) process.env[match[1]] = value;
    }
  } catch (error) { if (error.code !== 'ENOENT') throw error; }
}

function parseArgs(tokens) {
  const options = {};
  for (let i = 0; i < tokens.length; i += 1) {
    const token = tokens[i];
    if (!token.startsWith('--')) fail(`Unexpected argument: ${token}`);
    const key = token.slice(2);
    if (key === 'approve-paid') options[key] = true;
    else {
      const value = tokens[++i];
      if (!value || value.startsWith('--')) fail(`Missing value for --${key}`);
      options[key] = value;
    }
  }
  return options;
}

async function jsonResponse(response, label) {
  const text = await response.text();
  if (!response.ok) fail(`${label} failed (HTTP ${response.status}): ${text}`);
  let result;
  try { result = JSON.parse(text); } catch { fail(`${label} returned invalid JSON: ${text}`); }
  if (result.code !== undefined && result.code !== 0) fail(`${label} failed: ${text}`);
  return result;
}

async function getBalance(label) {
  const result = await jsonResponse(await fetch(`${baseUrl()}/account/balance`, { headers: authHeaders() }), label);
  const balance = Number(result.data?.balance);
  const frozen = Number(result.data?.frozen || 0);
  if (!Number.isFinite(balance) || !Number.isFinite(frozen)) fail(`${label} returned invalid balance data.`);
  console.log(`TRIPO_CREDIT ${label} balance=${balance.toFixed(2)} frozen=${frozen.toFixed(2)}`);
  return { balance, frozen };
}

async function uploadModel(filePath) {
  const bytes = await fs.readFile(filePath);
  if (bytes.length > 150 * 1024 * 1024) fail('Model exceeds Tripo 150 MB upload limit.');
  const form = new FormData();
  form.append('file', new Blob([bytes], { type: 'model/gltf-binary' }), path.basename(filePath));
  const result = await jsonResponse(await fetch(`${baseUrl()}/files`, { method: 'POST', headers: authHeaders(), body: form }), 'model upload');
  const token = result.data?.file_token;
  if (!token) fail('Model upload response did not contain data.file_token.');
  return token;
}

async function createTask(endpoint, body, label) {
  const result = await jsonResponse(await fetch(`${baseUrl()}${endpoint}`, {
    method: 'POST', headers: authHeaders(true), body: JSON.stringify(body),
  }), label);
  const taskId = result.data?.task_id;
  if (!taskId) fail(`${label} did not return data.task_id.`);
  console.log(`TRIPO_TASK ${label} task_id=${taskId}`);
  return taskId;
}

async function pollTask(taskId, label) {
  const started = Date.now();
  while (Date.now() - started < TIMEOUT_MS) {
    const result = await jsonResponse(await fetch(`${baseUrl()}/tasks/${encodeURIComponent(taskId)}`, { headers: authHeaders() }), `${label} poll`);
    const task = result.data || result;
    const status = String(task.status || '').toLowerCase();
    if (status === 'success' || status === 'succeeded') {
      console.log(`TRIPO_TASK_DONE ${label} task_id=${taskId} credits=${Number(task.credits_consumed || 0).toFixed(2)}`);
      return task;
    }
    if (['failed', 'failure', 'cancelled', 'canceled'].includes(status)) fail(`${label} task ended with ${status}.`);
    await new Promise((resolve) => setTimeout(resolve, POLL_MS));
  }
  fail(`${label} timed out.`);
}

function modelUrl(task) {
  const candidate = task.output?.model_url || task.output?.model || task.output?.glb;
  return typeof candidate === 'string' ? candidate : candidate?.url;
}

async function download(url, output) {
  if (!url) fail(`Task did not provide output.model_url.`);
  const response = await fetch(url);
  if (!response.ok) fail(`Download failed (HTTP ${response.status}).`);
  await fs.mkdir(path.dirname(output), { recursive: true });
  await fs.writeFile(output, Buffer.from(await response.arrayBuffer()));
  return path.resolve(output);
}

async function paidStep({ label, endpoint, body, expectedCredits, ledger, output }) {
  if (!ledger.approved) fail(`Refusing paid ${label} without --approve-paid.`);
  const before = await getBalance(`${label}:before`);
  if (ledger.spent + expectedCredits > ledger.max) fail(`${label} would exceed max additional credits ${ledger.max}.`);
  if (before.balance < expectedCredits) fail(`${label} requires ${expectedCredits} credits but balance is ${before.balance}.`);
  const taskId = await createTask(endpoint, body, label);
  const task = await pollTask(taskId, label);
  const after = await getBalance(`${label}:after`);
  const reported = Number(task.credits_consumed || 0);
  const observed = Math.max(0, before.balance - after.balance);
  const charged = Math.max(reported, observed);
  ledger.spent += charged;
  ledger.steps.push({ label, task_id: taskId, expected_credits: expectedCredits, reported_credits: reported, observed_balance_delta: observed, balance_before: before.balance, balance_after: after.balance });
  if (ledger.spent > ledger.max) fail(`Credit limit exceeded: ${ledger.spent} > ${ledger.max}. Stop immediately.`);
  return { taskId, task, output: output ? await download(modelUrl(task), output) : undefined };
}

function presetsFor(rigType, moveOverride, attackOverride) {
  const move = moveOverride || ({ biped: 'preset:walk', quadruped: 'preset:quadruped:walk', hexapod: 'preset:hexapod:walk', octopod: 'preset:octopod:walk', serpentine: 'preset:serpentine:march', aquatic: 'preset:aquatic:march' })[rigType];
  const attack = attackOverride || (rigType === 'biped' ? 'preset:slash' : undefined);
  if (!move) fail(`No official movement preset is mapped for rig_type=${rigType}.`);
  if (!attack) fail(`The official v2.5 preset list has no attack preset for rig_type=${rigType}; pass an explicitly reviewed --attack-preset or stop before paid retargeting.`);
  return { move, attack };
}

export async function run(options) {
  await loadEnv();
  const input = path.resolve(options.input || fail('Missing --input <model.glb>.'));
  const outputDir = path.resolve(options['output-dir'] || path.join(path.dirname(input), 'MON_SlimeGreen_Tripo_Test_Animated'));
  const max = Number(options['max-credits'] || DEFAULT_MAX_CREDITS);
  if (!Number.isFinite(max) || max <= 0 || max > DEFAULT_MAX_CREDITS) fail('--max-credits must be between 1 and 100.');
  await fs.access(input);
  const ledger = { approved: options['approve-paid'] === true, max, spent: 0, initial: await getBalance('initial'), steps: [] };
  const token = await uploadModel(input);
  const checkId = await createTask('/animations/rig-check', { input: token }, 'rig-check');
  const check = await pollTask(checkId, 'rig-check');
  const checkAfter = await getBalance('rig-check:after');
  ledger.steps.push({ label: 'rig-check', task_id: checkId, reported_credits: Number(check.credits_consumed || 0), balance_before: ledger.initial.balance, balance_after: checkAfter.balance });
  if (!check.output?.riggable) fail('Tripo rig-check reported riggable=false; no paid task was submitted.');
  const rigType = check.output.rig_type;
  const { move, attack } = presetsFor(rigType, options['move-preset'], options['attack-preset']);
  const model = options['rig-model'] || (rigType === 'biped' ? 'v1.0-20240301' : 'v2.5-20260210');
  // The pricing page says 25 credits, while the current endpoint documentation's
  // task-result example shows 30. Reserve the higher official figure; record the
  // actual task and balance delta after completion.
  const rig = await paidStep({ label: 'auto-rig', endpoint: '/animations/rig', expectedCredits: 30, ledger,
    body: { input: token, model, rig_type: rigType, spec: 'mixamo', out_format: 'glb' }, output: path.join(outputDir, 'SK_MON_SlimeGreen_Tripo_Test_Rigged.glb') });
  const moveResult = await paidStep({ label: 'move-retarget', endpoint: '/animations/retarget', expectedCredits: 10, ledger,
    body: { input: rig.taskId, animation: move, out_format: 'glb', bake_animation: true, export_with_geometry: true, animate_in_place: true }, output: path.join(outputDir, 'AS_MON_SlimeGreen_Move.glb') });
  const attackResult = await paidStep({ label: 'attack-retarget', endpoint: '/animations/retarget', expectedCredits: 10, ledger,
    body: { input: rig.taskId, animation: attack, out_format: 'glb', bake_animation: true, export_with_geometry: true, animate_in_place: true }, output: path.join(outputDir, 'AS_MON_SlimeGreen_Attack.glb') });
  ledger.final = await getBalance('final');
  const report = { status: 'success', input, rig_type: rigType, rig_model: model, presets: { move, attack }, outputs: { rigged: rig.output, move: moveResult.output, attack: attackResult.output }, credit: ledger };
  await fs.mkdir(outputDir, { recursive: true });
  await fs.writeFile(path.join(outputDir, 'tripo-animation-report.json'), JSON.stringify(report, null, 2));
  console.log(`TRIPO_ANIMATION_OK spent=${ledger.spent.toFixed(2)} max=${ledger.max}`);
  return report;
}

if (path.resolve(process.argv[1] || '') === fileURLToPath(import.meta.url)) {
  run(parseArgs(process.argv.slice(2))).catch((error) => { console.error(`tripo-animation: ${error.message}`); process.exitCode = 1; });
}
