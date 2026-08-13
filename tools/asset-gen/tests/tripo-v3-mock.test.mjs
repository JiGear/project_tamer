import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import fs from 'node:fs/promises';
import http from 'node:http';
import os from 'node:os';
import path from 'node:path';
import process from 'node:process';
import test from 'node:test';
import { fileURLToPath } from 'node:url';

const HERE = path.dirname(fileURLToPath(import.meta.url));
const CLI = path.resolve(HERE, '..', 'gen.mjs');
const PNG = Buffer.from('iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADElEQVR42mP4z8AAAAMBAQDJ/pLvAAAAAElFTkSuQmCC', 'base64');
const GLB = Buffer.from('mock-glb-download');

function run(args, env = {}) {
  return new Promise((resolve) => {
    const child = spawn(process.execPath, [CLI, ...args], { env: { ...process.env, ...env }, windowsHide: true });
    let stdout = ''; let stderr = '';
    child.stdout.on('data', (data) => { stdout += data; });
    child.stderr.on('data', (data) => { stderr += data; });
    child.on('exit', (code) => resolve({ code, stdout, stderr }));
  });
}

test('direct paid command fails closed before reading a key or contacting a server', async () => {
  const result = await run(['model', '--image', 'missing.png', '--out', 'missing.glb'], { TRIPO_API_BASE: 'http://127.0.0.1:1/v3', TRIPO_API_KEY: '' });
  assert.equal(result.code, 1);
  assert.match(result.stderr, /without --approve-paid/);
  assert.doesNotMatch(result.stderr, /TRIPO_API_KEY/);
});

test('v3 upload, task, poll and download work against a local mock only', async () => {
  const temporary = await fs.mkdtemp(path.join(os.tmpdir(), 'tamer-tripo-api-'));
  const image = path.join(temporary, 'concept.png');
  const output = path.join(temporary, 'model.glb');
  await fs.writeFile(image, PNG);
  const requests = [];
  const server = http.createServer((request, response) => {
    const chunks = [];
    request.on('data', (chunk) => chunks.push(chunk));
    request.on('end', () => {
      requests.push({ method: request.method, url: request.url, authorization: request.headers.authorization, body: Buffer.concat(chunks) });
      if (request.method === 'POST' && request.url === '/v3/files') {
        response.setHeader('content-type', 'application/json'); response.end(JSON.stringify({ data: { file_token: 'mock-file' } }));
      } else if (request.method === 'POST' && request.url === '/v3/generation/image-to-model') {
        response.setHeader('content-type', 'application/json'); response.end(JSON.stringify({ data: { task_id: 'mock-task' } }));
      } else if (request.method === 'GET' && request.url === '/v3/tasks/mock-task') {
        response.setHeader('content-type', 'application/json'); response.end(JSON.stringify({ data: { task_id: 'mock-task', status: 'success', output: { model: `http://127.0.0.1:${server.address().port}/download/model.glb` } } }));
      } else if (request.method === 'GET' && request.url === '/download/model.glb') {
        response.setHeader('content-type', 'model/gltf-binary'); response.end(GLB);
      } else { response.statusCode = 404; response.end('not found'); }
    });
  });
  await new Promise((resolve) => server.listen(0, '127.0.0.1', resolve));
  try {
    const base = `http://127.0.0.1:${server.address().port}/v3`;
    const result = await run(['model', '--image', image, '--out', output, '--approve-paid', '--json'], { TRIPO_API_BASE: base, TRIPO_API_KEY: 'mock-secret' });
    assert.equal(result.code, 0, result.stderr);
    assert.deepEqual(await fs.readFile(output), GLB);
    assert.deepEqual(requests.map(({ method, url }) => `${method} ${url}`), ['POST /v3/files', 'POST /v3/generation/image-to-model', 'GET /v3/tasks/mock-task', 'GET /download/model.glb']);
    assert.ok(requests.slice(0, 3).every((request) => request.authorization === 'Bearer mock-secret'));
    assert.match(requests[1].body.toString(), /"input":"mock-file"/);
    assert.doesNotMatch(`${result.stdout}${result.stderr}`, /mock-secret/);
  } finally {
    await new Promise((resolve) => server.close(resolve));
    await fs.rm(temporary, { recursive: true, force: true });
  }
});
