#!/usr/bin/env node
// Zero-dependency Midjourney-to-Tripo CLI. Requires Node.js 18+ (global fetch).

import fs from 'node:fs/promises';
import path from 'node:path';
import process from 'node:process';
import { fileURLToPath } from 'node:url';

// Provider URLs and defaults are intentionally centralized: update these when APIs change.
const DEFAULT_TRIPO_API_BASE = 'https://openapi.tripo3d.ai/v3';
const tripoApiBase = () => (process.env.TRIPO_API_BASE || DEFAULT_TRIPO_API_BASE).replace(/\/$/, '');
const tripoUploadEndpoint = () => `${tripoApiBase()}/files`;
const tripoTaskEndpoint = () => `${tripoApiBase()}/tasks`;
const DEFAULT_TRIPO_MODEL_VERSION = 'v3.0-20250812';
const TRIPO_POLL_INTERVAL_MS = 5_000;
const TRIPO_TIMEOUT_MS = 10 * 60_000;

const SCRIPT_DIR = path.dirname(fileURLToPath(import.meta.url));
const DOTENV_PATH = path.join(SCRIPT_DIR, 'Tripo.env');

function usage() {
  return `Usage:
  node tools/asset-gen/gen.mjs multiview --image <path.png> --out-dir <folder> --approve-paid [--json]
  node tools/asset-gen/gen.mjs model (--image <path.png> | --views-dir <folder>) [--texture true] [--model-version <id>] --out <path.glb> --approve-paid [--json]`;
}

function fail(message) {
  throw new Error(message);
}

function parseArgs(tokens) {
  const [command, ...rest] = tokens;
  const options = {};
  for (let index = 0; index < rest.length; index += 1) {
    const token = rest[index];
    if (!token.startsWith('--')) fail(`Unexpected argument: ${token}\n${usage()}`);
    const name = token.slice(2);
    if (name === 'json' || name === 'approve-paid') {
      options[name] = true;
      continue;
    }
    const value = rest[index + 1];
    if (!value || value.startsWith('--')) fail(`Missing value for --${name}`);
    options[name] = value;
    index += 1;
  }
  return { command, options };
}

async function loadDotEnv(filePath) {
  try {
    const source = await fs.readFile(filePath, 'utf8');
    for (const rawLine of source.split(/\r?\n/)) {
      const line = rawLine.trim();
      if (!line || line.startsWith('#')) continue;
      const match = line.match(/^(?:export\s+)?([A-Za-z_][A-Za-z0-9_]*)\s*=\s*(.*)$/);
      if (!match) continue;
      const [, key, rawValue] = match;
      let value = rawValue.trim();
      if ((value.startsWith('"') && value.endsWith('"')) || (value.startsWith("'") && value.endsWith("'"))) {
        value = value.slice(1, -1);
      } else {
        value = value.replace(/\s+#.*$/, '').trim();
      }
      if (process.env[key] === undefined) process.env[key] = value;
    }
  } catch (error) {
    if (error.code !== 'ENOENT') throw error;
  }
}

function requiredEnv(name) {
  const value = process.env[name];
  if (!value) fail(`Missing ${name}. Add it to ${DOTENV_PATH}.`);
  return value;
}

function requiredOption(options, name) {
  const value = options[name];
  if (!value) fail(`Missing --${name}\n${usage()}`);
  return value;
}

function parseBoolean(value, defaultValue) {
  if (value === undefined) return defaultValue;
  if (value === 'true') return true;
  if (value === 'false') return false;
  fail('--texture must be true or false.');
}

async function readImage(filePath) {
  const absolutePath = path.resolve(filePath);
  const bytes = await fs.readFile(absolutePath);
  const extension = path.extname(absolutePath).toLowerCase();
  const mimeType = { '.png': 'image/png', '.jpg': 'image/jpeg', '.jpeg': 'image/jpeg', '.webp': 'image/webp' }[extension];
  if (!mimeType) fail(`Unsupported image extension for ${absolutePath}. Use PNG, JPG, JPEG, or WEBP.`);
  return { absolutePath, bytes, mimeType };
}

async function writeBinary(outputPath, bytes) {
  const absolutePath = path.resolve(outputPath);
  await fs.mkdir(path.dirname(absolutePath), { recursive: true });
  await fs.writeFile(absolutePath, bytes);
  return absolutePath;
}

async function readJson(response, description) {
  const body = await response.text();
  if (!response.ok) fail(`${description} failed (HTTP ${response.status}): ${body}`);
  try {
    return JSON.parse(body);
  } catch {
    fail(`${description} returned invalid JSON: ${body}`);
  }
}

async function uploadTripoImage(image) {
  const form = new FormData();
  form.append('file', new Blob([image.bytes], { type: image.mimeType }), path.basename(image.absolutePath));
  const response = await fetch(tripoUploadEndpoint(), {
    method: 'POST',
    headers: { Authorization: `Bearer ${requiredEnv('TRIPO_API_KEY')}` },
    body: form,
  });
  const result = await readJson(response, 'Tripo image upload');
  const fileToken = result.data?.file_token;
  if (!fileToken) fail(`Tripo upload response did not include data.file_token: ${JSON.stringify(result)}`);
  return fileToken;
}

async function createTripoTask(endpoint, body, description) {
  const response = await fetch(`${tripoApiBase()}${endpoint}`, {
    method: 'POST',
    headers: { Authorization: `Bearer ${requiredEnv('TRIPO_API_KEY')}`, 'Content-Type': 'application/json' },
    body: JSON.stringify(body),
  });
  const result = await readJson(response, description);
  const taskId = result.data?.task_id;
  if (!taskId) fail(`Tripo task response did not include data.task_id: ${JSON.stringify(result)}`);
  return taskId;
}

function tripoModelUrl(task) {
  const output = task.output || task.result || {};
  const candidate = output.pbr_model || output.model || output.glb || output.model_url || task.pbr_model || task.model || task.model_url;
  return typeof candidate === 'string' ? candidate : candidate?.url;
}

async function pollTripoTask(taskId, requireModel = true) {
  const startedAt = Date.now();
  while (Date.now() - startedAt < TRIPO_TIMEOUT_MS) {
    const response = await fetch(`${tripoTaskEndpoint()}/${encodeURIComponent(taskId)}`, {
      headers: { Authorization: `Bearer ${requiredEnv('TRIPO_API_KEY')}` },
    });
    const result = await readJson(response, 'Tripo task status request');
    const task = result.data || result;
    const status = String(task.status || '').toLowerCase();
    console.error(`Tripo task ${taskId}: ${status || 'unknown'}`);
    if (['success', 'succeeded'].includes(status)) {
      const url = tripoModelUrl(task);
      if (!url && requireModel) fail(`Tripo successful task did not include a model URL: ${JSON.stringify(result)}`);
      return { status, url };
    }
    if (['failed', 'failure', 'cancelled', 'canceled'].includes(status)) {
      fail(`Tripo task ${taskId} ended with ${status}: ${JSON.stringify(task)}`);
    }
    await new Promise((resolve) => setTimeout(resolve, TRIPO_POLL_INTERVAL_MS));
  }
  fail(`Tripo task ${taskId} timed out after ${TRIPO_TIMEOUT_MS / 60_000} minutes.`);
}

async function runModel(options) {
  if (!options['approve-paid']) fail('Refusing a paid Tripo request without --approve-paid. Use the asset runner --approve-tripo gate or approve the direct call explicitly.');
  const output = requiredOption(options, 'out');
  const texture = parseBoolean(options.texture, true);
  let endpoint = '/generation/image-to-model';
  let body;
  if (options['views-dir']) {
    endpoint = '/generation/multiview-to-model';
    const directory = path.resolve(options['views-dir']);
    const keys = ['front', 'left', 'back', 'right'];
    const inputs = [];
    for (const key of keys) {
      const candidate = path.join(directory, `${key}.png`);
      try { await fs.access(candidate); inputs.push({ [key]: await uploadTripoImage(await readImage(candidate)) }); } catch (error) { if (key === 'front') throw new Error(`Multiview requires ${candidate}.`); }
    }
    if (inputs.length < 2) fail('Multiview requires front plus at least one additional view.');
    body = { inputs, model: options['model-version'] || DEFAULT_TRIPO_MODEL_VERSION, texture, pbr: texture, texture_alignment: 'original_image', orientation: texture ? 'align_image' : 'default', face_limit: Number(options['face-limit'] || 20000) };
  } else {
    const image = await readImage(requiredOption(options, 'image'));
    body = { input: await uploadTripoImage(image), model: options['model-version'] || DEFAULT_TRIPO_MODEL_VERSION, texture, pbr: texture, texture_alignment: 'original_image', orientation: texture ? 'align_image' : 'default', face_limit: Number(options['face-limit'] || 20000) };
  }
  const taskId = await createTripoTask(endpoint, body, 'Tripo model task creation');
  const completed = await pollTripoTask(taskId);
  const response = await fetch(completed.url);
  if (!response.ok) fail(`Tripo model download failed (HTTP ${response.status}): ${await response.text()}`);
  const absoluteOutput = await writeBinary(output, Buffer.from(await response.arrayBuffer()));
  return { command: 'model', taskId, modelVersion: options['model-version'] || DEFAULT_TRIPO_MODEL_VERSION, outputs: [absoluteOutput] };
}

async function runMultiview(options) {
  if (!options['approve-paid']) fail('Refusing a paid Tripo request without --approve-paid. Use the asset runner --approve-tripo gate or approve the direct call explicitly.');
  const image = await readImage(requiredOption(options, 'image'));
  const outDir = path.resolve(requiredOption(options, 'out-dir'));
  const taskId = await createTripoTask('/generation/image-to-multiview', { input: await uploadTripoImage(image) }, 'Tripo multiview task creation');
  const completed = await pollTripoTask(taskId, false);
  const taskResponse = await fetch(`${tripoTaskEndpoint()}/${encodeURIComponent(taskId)}`, { headers: { Authorization: `Bearer ${requiredEnv('TRIPO_API_KEY')}` } });
  const task = (await readJson(taskResponse, 'Tripo multiview result request')).data;
  const output = task?.output || {};
  const names = { front: output.front_view_url, left: output.left_view_url, back: output.back_view_url, right: output.right_view_url };
  const outputs = [];
  for (const [name, url] of Object.entries(names)) { if (!url) fail(`Tripo multiview result is missing ${name}_view_url.`); const response = await fetch(url); if (!response.ok) fail(`Tripo ${name} view download failed (HTTP ${response.status}).`); outputs.push(await writeBinary(path.join(outDir, `${name}.png`), Buffer.from(await response.arrayBuffer()))); }
  return { command: 'multiview', taskId, outputs, status: completed.status };
}

async function main() {
  await loadDotEnv(DOTENV_PATH);
  const { command, options } = parseArgs(process.argv.slice(2));
  if (!command || command === '--help' || command === 'help') {
    console.log(usage());
    return;
  }
  const result = command === 'model' ? await runModel(options) : command === 'multiview' ? await runMultiview(options) : fail(`Unknown subcommand: ${command}\n${usage()}`);
  for (const output of result.outputs) console.log(output);
  if (options.json) console.log(JSON.stringify(result));
}

main().catch((error) => {
  console.error(`asset-gen: ${error.message}`);
  process.exitCode = 1;
});
