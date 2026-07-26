#!/usr/bin/env node
// Zero-dependency Midjourney-to-Tripo CLI. Requires Node.js 18+ (global fetch).

import fs from 'node:fs/promises';
import path from 'node:path';
import process from 'node:process';
import { fileURLToPath } from 'node:url';

// Provider URLs and defaults are intentionally centralized: update these when APIs change.
const TRIPO_API_BASE = 'https://api.tripo3d.ai/v2/openapi';
const TRIPO_UPLOAD_ENDPOINT = `${TRIPO_API_BASE}/upload/sts`;
const TRIPO_TASK_ENDPOINT = `${TRIPO_API_BASE}/task`;
const DEFAULT_TRIPO_MODEL_VERSION = 'v2.5-20250123';
const TRIPO_POLL_INTERVAL_MS = 5_000;
const TRIPO_TIMEOUT_MS = 10 * 60_000;

const SCRIPT_DIR = path.dirname(fileURLToPath(import.meta.url));
const DOTENV_PATH = path.join(SCRIPT_DIR, '.env');

function usage() {
  return `Usage:
  node tools/asset-gen/gen.mjs model --image <path.png> [--texture true] [--model-version <id>] --out <path.glb> [--json]`;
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
    if (name === 'json') {
      options.json = true;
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
  const response = await fetch(TRIPO_UPLOAD_ENDPOINT, {
    method: 'POST',
    headers: { Authorization: `Bearer ${requiredEnv('TRIPO_API_KEY')}` },
    body: form,
  });
  const result = await readJson(response, 'Tripo image upload');
  const fileToken = result.data?.file_token || result.data?.image_token;
  const type = { 'image/png': 'png', 'image/jpeg': 'jpg', 'image/webp': 'webp' }[image.mimeType];
  if (!fileToken || !type) fail(`Tripo upload response did not include an image token: ${JSON.stringify(result)}`);
  return { file_token: fileToken, type };
}

async function createTripoTask(uploadedFile, options) {
  // Assumption: Tripo v2 accepts the upload response directly as the task's file field.
  const response = await fetch(TRIPO_TASK_ENDPOINT, {
    method: 'POST',
    headers: { Authorization: `Bearer ${requiredEnv('TRIPO_API_KEY')}`, 'Content-Type': 'application/json' },
    body: JSON.stringify({
      type: 'image_to_model',
      file: { type: uploadedFile.type, file_token: uploadedFile.file_token },
      texture: parseBoolean(options.texture, true),
      model_version: options['model-version'] || DEFAULT_TRIPO_MODEL_VERSION,
    }),
  });
  const result = await readJson(response, 'Tripo task creation');
  const taskId = result.data?.task_id;
  if (!taskId) fail(`Tripo task response did not include data.task_id: ${JSON.stringify(result)}`);
  return taskId;
}

function tripoModelUrl(task) {
  const output = task.output || task.result || {};
  const candidate = output.pbr_model || output.model || output.glb || output.model_url || task.pbr_model || task.model || task.model_url;
  return typeof candidate === 'string' ? candidate : candidate?.url;
}

async function pollTripoTask(taskId) {
  const startedAt = Date.now();
  while (Date.now() - startedAt < TRIPO_TIMEOUT_MS) {
    const response = await fetch(`${TRIPO_TASK_ENDPOINT}/${encodeURIComponent(taskId)}`, {
      headers: { Authorization: `Bearer ${requiredEnv('TRIPO_API_KEY')}` },
    });
    const result = await readJson(response, 'Tripo task status request');
    const task = result.data || result;
    const status = String(task.status || '').toLowerCase();
    console.error(`Tripo task ${taskId}: ${status || 'unknown'}`);
    if (['success', 'succeeded'].includes(status)) {
      const url = tripoModelUrl(task);
      if (!url) fail(`Tripo successful task did not include a model URL: ${JSON.stringify(result)}`);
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
  const image = await readImage(requiredOption(options, 'image'));
  const output = requiredOption(options, 'out');
  const uploadedFile = await uploadTripoImage(image);
  const taskId = await createTripoTask(uploadedFile, options);
  const completed = await pollTripoTask(taskId);
  const response = await fetch(completed.url);
  if (!response.ok) fail(`Tripo model download failed (HTTP ${response.status}): ${await response.text()}`);
  const absoluteOutput = await writeBinary(output, Buffer.from(await response.arrayBuffer()));
  return { command: 'model', taskId, modelVersion: options['model-version'] || DEFAULT_TRIPO_MODEL_VERSION, outputs: [absoluteOutput] };
}

async function main() {
  await loadDotEnv(DOTENV_PATH);
  const { command, options } = parseArgs(process.argv.slice(2));
  if (!command || command === '--help' || command === 'help') {
    console.log(usage());
    return;
  }
  const result = command === 'model' ? await runModel(options) : fail(`Unknown subcommand: ${command}\n${usage()}`);
  for (const output of result.outputs) console.log(output);
  if (options.json) console.log(JSON.stringify(result));
}

main().catch((error) => {
  console.error(`asset-gen: ${error.message}`);
  process.exitCode = 1;
});
