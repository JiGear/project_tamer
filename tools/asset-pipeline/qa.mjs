#!/usr/bin/env node
// Offline regression checks for the resumable stages. No network, Blender, or Unreal required.

import assert from 'node:assert/strict';
import { spawnSync } from 'node:child_process';
import fs from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import process from 'node:process';
import { fileURLToPath } from 'node:url';

const HERE = path.dirname(fileURLToPath(import.meta.url));
const runner = path.join(HERE, 'runner.mjs');
const tinyPng = Buffer.from('iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADElEQVR42mP4z8AAAAMBAQDJ/pLvAAAAAElFTkSuQmCC', 'base64');

function run(args, env) {
  const result = spawnSync(process.execPath, [runner, ...args], { encoding: 'utf8', env: { ...process.env, ...env }, windowsHide: true });
  if (result.status !== 0) throw new Error(`runner failed (${result.status}):\n${result.stdout}\n${result.stderr}`);
  return `${result.stdout}${result.stderr}`;
}

const root = await fs.mkdtemp(path.join(os.tmpdir(), 'tamer-asset-pipeline-qa-'));
try {
  const spec = { id: 'QA-PET', category: 'pet', team: 'ally', features: 'small friendly test creature', negatives: 'text', threeD: { enabled: true } };
  const specPath = path.join(root, 'QA-PET.json');
  const assetsRoot = path.join(root, 'assets');
  const env = { ASSET_PIPELINE_ASSETS_ROOT: assetsRoot };
  await fs.writeFile(specPath, `${JSON.stringify(spec)}\n`);

  const promptOutput = run(['run', specPath, '--from', 'prompt', '--to', 'prompt'], env);
  assert.match(promptOutput, /Stopped at requested --to prompt/);
  const assetDir = path.join(assetsRoot, spec.id);
  const prompt = await fs.readFile(path.join(assetDir, 'prompt.txt'), 'utf8');
  assert.match(prompt, /small friendly test creature/);
  assert.doesNotMatch(prompt, /REPLACE_WITH_LOCKED_MJ_SREF/);
  assert.equal(JSON.parse(await fs.readFile(path.join(assetDir, 'state.json'), 'utf8')).stage, 'awaiting-image');

  const imageOutput = run(['run', specPath], env);
  assert.match(imageOutput, /MANUAL Midjourney image/);
  await fs.writeFile(path.join(assetDir, 'concept.png'), tinyPng);
  const gateOutput = run(['run', specPath], env);
  assert.match(gateOutput, /MANUAL gate1 confirmation/);
  await fs.access(path.join(assetDir, 'silhouette.png'));
  assert.match(await fs.readFile(path.join(assetDir, 'gate1-report.json'), 'utf8'), /"result"/);
  assert.match(run(['status', spec.id], env), /QA-PET\s+awaiting-gate1-confirm/);
  const tripoOutput = run(['run', specPath, '--confirm', 'gate1'], env);
  assert.match(tripoOutput, /MANUAL Tripo approval/);
  assert.doesNotMatch(tripoOutput, /Executing:/);
  assert.match(run(['status', spec.id], env), /QA-PET\s+awaiting-tripo-approval/);
  const approvedTripo = run(['run', specPath, '--approve-tripo', '--to', 'tripo'], env);
  assert.match(approvedTripo, /Stopped at requested --to tripo/);
  assert.match(run(['status', spec.id], env), /QA-PET\s+model3d/);

  console.log('asset-pipeline QA passed: prompt, manual Midjourney image, PNG gate, Tripo approval, and state resume.');
} finally {
  await fs.rm(root, { recursive: true, force: true });
}
