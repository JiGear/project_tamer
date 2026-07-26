#!/usr/bin/env node
// Zero-dependency asset generation CLI. Requires Node.js 18+ (global fetch).

import fs from 'node:fs/promises';
import path from 'node:path';
import process from 'node:process';
import { fileURLToPath } from 'node:url';

// Provider URLs and defaults are intentionally centralized: update these when APIs change.
const GEMINI_API_BASE = 'https://generativelanguage.googleapis.com/v1beta';
const DEFAULT_GEMINI_IMAGE_MODEL = 'gemini-2.5-flash-image';
const OPENAI_IMAGE_URL = 'https://api.openai.com/v1/images/generations';
const DEFAULT_OPENAI_IMAGE_MODEL = 'gpt-image-1';
const TRIPO_API_BASE = 'https://api.tripo3d.ai/v2/openapi';
const TRIPO_UPLOAD_ENDPOINT = `${TRIPO_API_BASE}/upload`;
const TRIPO_TASK_ENDPOINT = `${TRIPO_API_BASE}/task`;
const DEFAULT_TRIPO_MODEL_VERSION = 'v2.5-20250123';
const TRIPO_POLL_INTERVAL_MS = 5_000;
const TRIPO_TIMEOUT_MS = 10 * 60_000;

const SCRIPT_DIR = path.dirname(fileURLToPath(import.meta.url));
const DOTENV_PATH = path.join(SCRIPT_DIR, '.env');

function usage() {
  return `Usage:
  node tools/asset-gen/gen.mjs image --prompt "<text>" [--ref <path.png>] [--provider gemini|openai] [--n 1] [--model <id>] --out <path.png> [--json]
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

function parseCount(value) {
  const count = Number(value ?? '1');
  if (!Number.isInteger(count) || count < 1) fail('--n must be a positive integer.');
  return count;
}

function parseBoolean(value, defaultValue) {
  if (value === undefined) return defaultValue;
  if (value === 'true') return true;
  if (value === 'false') return false;
  fail('--texture must be true or false.');
}

function outputPathForIndex(outputPath, index) {
  if (index === 0) return outputPath;
  const parsed = path.parse(outputPath);
  return path.join(parsed.dir, `${parsed.name}_${index + 1}${parsed.ext || '.png'}`);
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

async function generateGemini(options) {
  const apiKey = requiredEnv('GEMINI_API_KEY');
  const model = options.model || process.env.GEMINI_IMAGE_MODEL || DEFAULT_GEMINI_IMAGE_MODEL;
  const parts = [{ text: requiredOption(options, 'prompt') }];
  if (options.ref) {
    const reference = await readImage(options.ref);
    parts.push({ inlineData: { mimeType: reference.mimeType, data: reference.bytes.toString('base64') } });
  }
  const endpoint = `${GEMINI_API_BASE}/models/${encodeURIComponent(model)}:generateContent?key=${encodeURIComponent(apiKey)}`;
  const response = await fetch(endpoint, {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify({ contents: [{ role: 'user', parts }] }),
  });
  const result = await readJson(response, 'Gemini image generation');
  const imagePart = result.candidates?.[0]?.content?.parts?.find((part) => part.inlineData?.data);
  if (!imagePart) fail(`Gemini response did not include image data: ${JSON.stringify(result)}`);
  return Buffer.from(imagePart.inlineData.data, 'base64');
}

async function generateOpenAI(options) {
  if (options.ref) fail('--ref is supported by the Gemini provider only.');
  const response = await fetch(OPENAI_IMAGE_URL, {
    method: 'POST',
    headers: {
      Authorization: `Bearer ${requiredEnv('OPENAI_API_KEY')}`,
      'Content-Type': 'application/json',
    },
    body: JSON.stringify({
      model: options.model || DEFAULT_OPENAI_IMAGE_MODEL,
      prompt: requiredOption(options, 'prompt'),
      response_format: 'b64_json',
    }),
  });
  const result = await readJson(response, 'OpenAI image generation');
  const encoded = result.data?.[0]?.b64_json;
  if (!encoded) fail(`OpenAI response did not include b64_json: ${JSON.stringify(result)}`);
  return Buffer.from(encoded, 'base64');
}

async function runImage(options) {
  requiredOption(options, 'prompt');
  const output = requiredOption(options, 'out');
  const provider = options.provider || 'gemini';
  if (!['gemini', 'openai'].includes(provider)) fail('--provider must be gemini or openai.');
  const count = parseCount(options.n);
  const outputs = [];
  for (let index = 0; index < count; index += 1) {
    const bytes = provider === 'gemini' ? await generateGemini(options) : await generateOpenAI(options);
    outputs.push(await writeBinary(outputPathForIndex(output, index), bytes));
  }
  return { command: 'image', provider, model: options.model || (provider === 'gemini' ? process.env.GEMINI_IMAGE_MODEL || DEFAULT_GEMINI_IMAGE_MODEL : DEFAULT_OPENAI_IMAGE_MODEL), outputs };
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
  const uploadedFile = result.data;
  if (!uploadedFile?.file_token || !uploadedFile?.type) fail(`Tripo upload response did not include data.file_token and data.type: ${JSON.stringify(result)}`);
  return uploadedFile;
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
  const result = command === 'image' ? await runImage(options) : command === 'model' ? await runModel(options) : fail(`Unknown subcommand: ${command}\n${usage()}`);
  for (const output of result.outputs) console.log(output);
  if (options.json) console.log(JSON.stringify(result));
}

main().catch((error) => {
  console.error(`asset-gen: ${error.message}`);
  process.exitCode = 1;
});
