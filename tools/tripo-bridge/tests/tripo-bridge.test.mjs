import assert from 'node:assert/strict';
import fs from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import test from 'node:test';
import { collectAsset, inspectGlb, makeFixtureGlb, validateManifest } from '../tripo-bridge.mjs';

function manifest(overrides = {}) {
  return {
    schema_version: 1, asset_id: 'QA_Tripo', display_name: 'QA fixture',
    source: { provider: 'tripo', task_id: 'mock-task', generated_at: '2026-01-01T00:00:00Z' },
    provenance: { prompt: 'offline test', cost_status: 'none', credits: 0 },
    license: { label: 'Local fixture', source_url: 'https://example.invalid/license', commercial_use_reviewed: true },
    intended_unreal: { asset_name: 'SM_QA_Tripo', destination: '/Game/Tamer/Art/Tripo/QA_Tripo', asset_type: 'static_mesh' },
    technical_budget: { max_triangles: 10, max_materials: 1, max_textures: 1, target_height_m: 1, height_tolerance_m: 0.001 },
    ...overrides,
  };
}

test('GLB fixture exposes deterministic structural facts', () => {
  const facts = inspectGlb(makeFixtureGlb());
  assert.equal(facts.glb_version, 2);
  assert.equal(facts.meshes, 1);
  assert.equal(facts.triangles, 1);
  assert.deepEqual(facts.bounds.size_m, [1, 1, 1]);
});

test('collect creates hash-addressed quarantine, intermediate and staging copies', async () => {
  const root = await fs.mkdtemp(path.join(os.tmpdir(), 'tamer-tripo-bridge-'));
  try {
    const sourceBytes = makeFixtureGlb();
    const result = await collectAsset({ manifest: manifest(), sourceBytes, root, sourcePath: 'mock.glb' });
    assert.equal(result.status, 'ready_for_unreal_import_review');
    assert.equal(result.unreal.destination, '/Game/Tamer/Art/Tripo/QA_Tripo');
    const copies = await Promise.all([result.paths.quarantine, result.paths.intermediate, result.paths.unreal_staging].map((file) => fs.readFile(file)));
    for (const copy of copies) assert.deepEqual(copy, sourceBytes);
    const handoff = JSON.parse(await fs.readFile(result.paths.handoff, 'utf8'));
    assert.equal(handoff.source.sha256, result.source.sha256);
    assert.equal(handoff.unreal.product_adoption, 'human_editor_required');
  } finally { await fs.rm(root, { recursive: true, force: true }); }
});

test('license uncertainty keeps a technically valid model in quarantine', async () => {
  const root = await fs.mkdtemp(path.join(os.tmpdir(), 'tamer-tripo-quarantine-'));
  try {
    const candidate = manifest({ license: { label: 'Unknown', commercial_use_reviewed: false } });
    const result = await collectAsset({ manifest: candidate, sourceBytes: makeFixtureGlb(), root });
    assert.equal(result.status, 'quarantine');
    assert.equal(result.paths.intermediate, null);
    assert.equal(result.paths.unreal_staging, null);
    await fs.access(result.paths.quarantine);
  } finally { await fs.rm(root, { recursive: true, force: true }); }
});

test('product destination and technical budgets are enforced', () => {
  const facts = inspectGlb(makeFixtureGlb());
  assert.throws(() => validateManifest(manifest({ intended_unreal: { asset_name: 'SM_QA', destination: '/Game/ThirdParty/QA', asset_type: 'static_mesh' } }), facts), /\/Game\/Tamer/);
  const validation = validateManifest(manifest({ technical_budget: { max_triangles: 0, max_materials: 1, max_textures: 1 } }), facts);
  assert.equal(validation.technical_pass, false);
  assert.deepEqual(validation.reasons, ['technical:triangles']);
});
