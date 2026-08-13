import assert from 'node:assert/strict';
import fs from 'node:fs/promises';
import http from 'node:http';
import os from 'node:os';
import path from 'node:path';
import test from 'node:test';

import { run } from '../tripo-animation.mjs';

function startMock() {
  let balance = 200;
  let sequence = 0;
  const tasks = new Map();
  const balances = [];
  const requests = [];
  const server = http.createServer((request, response) => {
    const send = (data, status = 200, type = 'application/json') => { response.writeHead(status, { 'Content-Type': type }); response.end(type === 'application/json' ? JSON.stringify(data) : data); };
    const chunks = [];
    request.on('data', (chunk) => chunks.push(chunk));
    request.on('end', () => {
      const body = Buffer.concat(chunks);
      requests.push({ method: request.method, url: request.url, body: body.toString('utf8') });
      if (request.url === '/v3/account/balance') { balances.push(balance); return send({ code: 0, data: { balance, frozen: 0 } }); }
      if (request.url === '/v3/files') return send({ code: 0, data: { file_token: 'file_mock' } });
      if (request.method === 'POST' && request.url?.startsWith('/v3/animations/')) {
        const endpoint = request.url;
        const id = `task_${++sequence}`;
        const payload = JSON.parse(body.toString('utf8'));
        const credit = endpoint.endsWith('rig-check') ? 0 : endpoint.endsWith('/rig') ? 30 : 10;
        balance -= credit;
        const output = endpoint.endsWith('rig-check') ? { riggable: true, rig_type: 'biped' } : { model_url: `http://127.0.0.1:${server.address().port}/model/${id}` };
        tasks.set(id, { task_id: id, status: 'success', output, credits_consumed: credit, payload });
        return send({ code: 0, data: { task_id: id } });
      }
      if (request.url?.startsWith('/v3/tasks/')) return send({ code: 0, data: tasks.get(request.url.split('/').pop()) });
      if (request.url?.startsWith('/model/')) return send(Buffer.from('glTF-mock'), 200, 'model/gltf-binary');
      return send({ code: 1 }, 404);
    });
  });
  return { server, requests, balances, tasks };
}

test('runs free rig check and three guarded paid tasks within 50 credits', async () => {
  const mock = startMock();
  await new Promise((resolve) => mock.server.listen(0, '127.0.0.1', resolve));
  const root = await fs.mkdtemp(path.join(os.tmpdir(), 'tamer-tripo-animation-'));
  const input = path.join(root, 'MON_SlimeGreen_Tripo_Test.glb');
  await fs.writeFile(input, Buffer.from('glTF-fixture'));
  process.env.TRIPO_API_KEY = 'test-only';
  process.env.TRIPO_API_BASE = `http://127.0.0.1:${mock.server.address().port}/v3`;
  process.env.TRIPO_POLL_MS = '1';
  try {
    const report = await run({ input, 'output-dir': path.join(root, 'out'), 'max-credits': '100', 'approve-paid': true });
    assert.equal(report.credit.spent, 50);
    assert.equal(report.credit.initial.balance, 200);
    assert.equal(report.credit.final.balance, 150);
    assert.deepEqual(report.presets, { move: 'preset:walk', attack: 'preset:slash' });
    assert.deepEqual([...mock.tasks.values()].map((task) => task.credits_consumed), [0, 30, 10, 10]);
    assert.ok(mock.balances.length >= 8, 'balance checked initially and around every paid call');
    await Promise.all(Object.values(report.outputs).map((file) => fs.access(file)));
  } finally {
    await new Promise((resolve) => mock.server.close(resolve));
    delete process.env.TRIPO_API_BASE;
    delete process.env.TRIPO_API_KEY;
  }
});

test('does not submit a paid task without explicit approval', async () => {
  const mock = startMock();
  await new Promise((resolve) => mock.server.listen(0, '127.0.0.1', resolve));
  const root = await fs.mkdtemp(path.join(os.tmpdir(), 'tamer-tripo-no-pay-'));
  const input = path.join(root, 'model.glb');
  await fs.writeFile(input, Buffer.from('glTF-fixture'));
  process.env.TRIPO_API_KEY = 'test-only';
  process.env.TRIPO_API_BASE = `http://127.0.0.1:${mock.server.address().port}/v3`;
  try {
    await assert.rejects(run({ input, 'output-dir': path.join(root, 'out'), 'max-credits': '100' }), /Refusing paid auto-rig/);
    assert.deepEqual([...mock.tasks.values()].map((task) => task.credits_consumed), [0]);
  } finally {
    await new Promise((resolve) => mock.server.close(resolve));
    delete process.env.TRIPO_API_BASE;
    delete process.env.TRIPO_API_KEY;
  }
});
