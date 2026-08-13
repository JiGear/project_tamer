#!/usr/bin/env node
import crypto from 'node:crypto';
import fs from 'node:fs/promises';
import path from 'node:path';
import process from 'node:process';
import { fileURLToPath } from 'node:url';

const HERE = path.dirname(fileURLToPath(import.meta.url));
const DEFAULT_ROOT = path.join(HERE, 'work');
const GLB_MAGIC = 0x46546c67;
const JSON_CHUNK = 0x4e4f534a;

function usage() {
  return `Usage:
  node tools/tripo-bridge/tripo-bridge.mjs validate --manifest <asset.json> --source <model.glb>
  node tools/tripo-bridge/tripo-bridge.mjs collect --manifest <asset.json> --source <model.glb> [--root <folder>]
  node tools/tripo-bridge/tripo-bridge.mjs dry-run [--asset-id <id>] [--root <folder>]`;
}
function fail(message) { throw new Error(message); }
function parseArgs(tokens) {
  const [command, ...rest] = tokens;
  const options = {};
  for (let i = 0; i < rest.length; i += 2) {
    if (!rest[i]?.startsWith('--') || !rest[i + 1] || rest[i + 1].startsWith('--')) fail(`Invalid arguments.\n${usage()}`);
    options[rest[i].slice(2)] = rest[i + 1];
  }
  return { command, options };
}
function required(options, name) { return options[name] || fail(`Missing --${name}.`); }
function validId(value, label = 'asset_id') {
  if (typeof value !== 'string' || !/^[A-Za-z][A-Za-z0-9_-]{1,63}$/.test(value)) fail(`${label} is invalid.`);
  return value;
}
function validAssetName(value) {
  if (typeof value !== 'string' || !/^(SM|SK)_[A-Za-z][A-Za-z0-9_]{1,61}$/.test(value)) fail('intended_unreal.asset_name must use SM_ or SK_.');
  return value;
}
function nonNegative(value, label) {
  if (!Number.isFinite(value) || value < 0) fail(`${label} must be a non-negative number.`);
  return value;
}
function hash(bytes) { return crypto.createHash('sha256').update(bytes).digest('hex'); }

export function inspectGlb(bytes) {
  if (!Buffer.isBuffer(bytes) || bytes.length < 20) fail('Source is too small to be GLB.');
  if (bytes.readUInt32LE(0) !== GLB_MAGIC) fail('Invalid GLB magic.');
  const version = bytes.readUInt32LE(4);
  if (version !== 2) fail(`Only GLB v2 is supported; found ${version}.`);
  if (bytes.readUInt32LE(8) !== bytes.length) fail('GLB declared length does not match file length.');
  let offset = 12;
  let document;
  const chunks = [];
  while (offset < bytes.length) {
    if (offset + 8 > bytes.length) fail('Truncated GLB chunk header.');
    const length = bytes.readUInt32LE(offset);
    const type = bytes.readUInt32LE(offset + 4);
    const end = offset + 8 + length;
    if (end > bytes.length) fail('GLB chunk exceeds file length.');
    chunks.push({ type: `0x${type.toString(16).padStart(8, '0')}`, bytes: length });
    if (type === JSON_CHUNK && !document) {
      const text = bytes.subarray(offset + 8, end).toString('utf8').replace(/[\u0000 ]+$/g, '');
      try { document = JSON.parse(text); } catch (error) { fail(`Invalid GLB JSON: ${error.message}`); }
    }
    offset = end;
  }
  if (!document || offset !== bytes.length) fail('GLB JSON chunk is missing or malformed.');
  const accessors = document.accessors ?? [];
  const meshes = document.meshes ?? [];
  const positionBounds = [];
  let primitives = 0;
  let triangles = 0;
  for (const mesh of meshes) for (const primitive of mesh.primitives ?? []) {
    primitives += 1;
    const accessorIndex = primitive.indices ?? primitive.attributes?.POSITION;
    const accessor = accessors[accessorIndex];
    if (!Number.isInteger(accessor?.count) || accessor.count < 0) fail('Primitive accessor count is missing.');
    const mode = primitive.mode ?? 4;
    if (mode === 4) triangles += Math.floor(accessor.count / 3);
    else if (mode === 5 || mode === 6) triangles += Math.max(0, accessor.count - 2);
    else fail(`Unsupported primitive mode ${mode}.`);
    const position = accessors[primitive.attributes?.POSITION];
    if (position?.min?.length >= 3 && position?.max?.length >= 3) positionBounds.push({ min: position.min, max: position.max });
  }
  let bounds = null;
  if (positionBounds.length) {
    const min = [0, 1, 2].map((axis) => Math.min(...positionBounds.map((item) => item.min[axis])));
    const max = [0, 1, 2].map((axis) => Math.max(...positionBounds.map((item) => item.max[axis])));
    bounds = { min_m: min, max_m: max, size_m: max.map((value, axis) => value - min[axis]) };
  }
  return {
    glb_version: version, chunks, scenes: (document.scenes ?? []).length,
    nodes: (document.nodes ?? []).length, meshes: meshes.length, primitives, triangles,
    materials: (document.materials ?? []).length, textures: (document.textures ?? []).length,
    images: (document.images ?? []).length, skins: (document.skins ?? []).length,
    animations: (document.animations ?? []).length, bounds,
  };
}

export function validateManifest(manifest, facts) {
  if (manifest?.schema_version !== 1) fail('schema_version must be 1.');
  const assetId = validId(manifest.asset_id);
  if (!manifest.display_name?.trim()) fail('display_name is required.');
  if (manifest.source?.provider !== 'tripo') fail('source.provider must be tripo.');
  if (!manifest.source.task_id?.trim() && !manifest.source.studio_download_reference?.trim()) fail('A Tripo task_id or Studio download reference is required.');
  if (!manifest.source.generated_at || Number.isNaN(Date.parse(manifest.source.generated_at))) fail('source.generated_at must be an ISO timestamp.');
  if (!manifest.provenance?.prompt?.trim()) fail('provenance.prompt is required.');
  if (!['none', 'unknown', 'paid'].includes(manifest.provenance?.cost_status)) fail('cost_status must be none, unknown, or paid.');
  if (manifest.provenance.credits !== undefined) nonNegative(manifest.provenance.credits, 'credits');
  if (!manifest.license?.label?.trim()) fail('license.label is required.');
  const unreal = manifest.intended_unreal ?? {};
  const assetName = validAssetName(unreal.asset_name);
  if (!/^\/Game\/Tamer(?:\/|$)/.test(unreal.destination ?? '') || unreal.destination.includes('..')) fail('Unreal destination must be /Game/Tamer/**.');
  if (!['static_mesh', 'skeletal_mesh'].includes(unreal.asset_type)) fail('asset_type must be static_mesh or skeletal_mesh.');
  const budget = manifest.technical_budget ?? {};
  for (const field of ['max_triangles', 'max_materials', 'max_textures']) nonNegative(budget[field], field);
  const checks = {
    triangles: { actual: facts.triangles, maximum: budget.max_triangles, pass: facts.triangles <= budget.max_triangles },
    materials: { actual: facts.materials, maximum: budget.max_materials, pass: facts.materials <= budget.max_materials },
    textures: { actual: facts.textures, maximum: budget.max_textures, pass: facts.textures <= budget.max_textures },
    asset_type: { expected: unreal.asset_type, skins: facts.skins, pass: unreal.asset_type === 'skeletal_mesh' ? facts.skins > 0 : facts.skins === 0 },
  };
  if (budget.target_height_m !== undefined) {
    nonNegative(budget.target_height_m, 'target_height_m');
    const tolerance = budget.height_tolerance_m ?? 0.02;
    nonNegative(tolerance, 'height_tolerance_m');
    const actual = facts.bounds?.size_m?.[2] ?? null;
    checks.height = { actual_m: actual, target_m: budget.target_height_m, tolerance_m: tolerance, pass: actual !== null && Math.abs(actual - budget.target_height_m) <= tolerance };
  }
  const technicalPass = Object.values(checks).every((check) => check.pass);
  const licenseReady = Boolean(/^https:\/\//.test(manifest.license.source_url ?? '') && manifest.license.commercial_use_reviewed === true);
  return {
    asset_id: assetId, asset_name: assetName, technical_pass: technicalPass,
    license_ready: licenseReady, staging_eligible: technicalPass && licenseReady, checks,
    reasons: [...Object.entries(checks).filter(([, check]) => !check.pass).map(([name]) => `technical:${name}`), ...(licenseReady ? [] : ['license:review_required'])],
  };
}

async function atomicWrite(destination, bytes) {
  await fs.mkdir(path.dirname(destination), { recursive: true });
  const temporary = `${destination}.tmp-${process.pid}-${crypto.randomUUID()}`;
  await fs.writeFile(temporary, bytes);
  await fs.rename(temporary, destination);
}

export async function collectAsset({ manifest, sourceBytes, root, sourcePath = null }) {
  const facts = inspectGlb(sourceBytes);
  const validation = validateManifest(manifest, facts);
  const sourceHash = hash(sourceBytes);
  const quarantineDir = path.join(root, 'quarantine', validation.asset_id, sourceHash);
  const intermediateDir = path.join(root, 'intermediate', validation.asset_id, sourceHash);
  const stagingDir = path.join(root, 'unreal-staging', validation.asset_id, sourceHash);
  const report = {
    schema_version: 1,
    status: validation.staging_eligible ? 'ready_for_unreal_import_review' : 'quarantine',
    collected_at: new Date().toISOString(), source: { path: sourcePath, sha256: sourceHash, bytes: sourceBytes.length },
    manifest_sha256: hash(Buffer.from(JSON.stringify(manifest))), manifest, glb: facts, validation,
    paths: { quarantine: path.join(quarantineDir, 'source.glb'), intermediate: null, unreal_staging: null, handoff: null },
    human_gates: ['scale/bounds/pivot', 'materials/textures', 'skeleton/weights/animation', 'collision/LOD/Nanite', 'silhouette/gameplay readability'],
  };
  await atomicWrite(report.paths.quarantine, sourceBytes);
  if (validation.staging_eligible) {
    const filename = `${validation.asset_name}.glb`;
    report.paths.intermediate = path.join(intermediateDir, filename);
    report.paths.unreal_staging = path.join(stagingDir, filename);
    report.paths.handoff = path.join(stagingDir, 'handoff.json');
    report.unreal = { destination: manifest.intended_unreal.destination, asset_name: validation.asset_name, asset_type: manifest.intended_unreal.asset_type, import_source_sha256: sourceHash, product_adoption: 'human_editor_required' };
    await atomicWrite(report.paths.intermediate, sourceBytes);
    await atomicWrite(report.paths.unreal_staging, sourceBytes);
    await atomicWrite(report.paths.handoff, Buffer.from(`${JSON.stringify(report, null, 2)}\n`));
  }
  await atomicWrite(path.join(quarantineDir, 'metadata.json'), Buffer.from(`${JSON.stringify(report, null, 2)}\n`));
  return report;
}

export function makeFixtureGlb() {
  const document = { asset: { version: '2.0', generator: 'Tamer dry-run' }, scene: 0, scenes: [{ nodes: [0] }], nodes: [{ mesh: 0 }], meshes: [{ primitives: [{ attributes: { POSITION: 0 }, mode: 4 }] }], accessors: [{ componentType: 5126, count: 3, type: 'VEC3', min: [-0.5, -0.5, 0], max: [0.5, 0.5, 1] }] };
  const json = Buffer.from(JSON.stringify(document));
  const padded = Buffer.alloc(Math.ceil(json.length / 4) * 4, 0x20); json.copy(padded);
  const output = Buffer.alloc(20 + padded.length);
  output.writeUInt32LE(GLB_MAGIC, 0); output.writeUInt32LE(2, 4); output.writeUInt32LE(output.length, 8);
  output.writeUInt32LE(padded.length, 12); output.writeUInt32LE(JSON_CHUNK, 16); padded.copy(output, 20);
  return output;
}
function fixtureManifest(assetId) {
  return {
    schema_version: 1, asset_id: assetId, display_name: 'Offline Mock Asset',
    source: { provider: 'tripo', studio_download_reference: 'offline-dry-run', generated_at: '2026-01-01T00:00:00Z', model_version: 'mock-v1' },
    provenance: { prompt: 'offline triangle fixture', input_references: [], cost_status: 'none', credits: 0 },
    license: { label: 'Local test fixture', source_url: 'https://example.invalid/tamer-fixture', commercial_use_reviewed: true },
    intended_unreal: { asset_name: `SM_${assetId.replace(/-/g, '_')}`, destination: `/Game/Tamer/Art/Tripo/${assetId}`, asset_type: 'static_mesh' },
    technical_budget: { max_triangles: 10, max_materials: 1, max_textures: 1, target_height_m: 1, height_tolerance_m: 0.001 },
  };
}

async function main() {
  const { command, options } = parseArgs(process.argv.slice(2));
  if (!command || command === 'help' || command === '--help') { console.log(usage()); return; }
  if (command === 'dry-run') {
    const assetId = validId(options['asset-id'] ?? 'T01_Mock', 'asset-id');
    const root = path.resolve(options.root ?? path.join(DEFAULT_ROOT, 'dry-run'));
    const report = await collectAsset({ manifest: fixtureManifest(assetId), sourceBytes: makeFixtureGlb(), root, sourcePath: 'generated:offline-fixture' });
    console.log('TRIPO_BRIDGE_DRY_RUN_OK');
    console.log(JSON.stringify({ status: report.status, source_sha256: report.source.sha256, paths: report.paths, unreal: report.unreal }, null, 2));
    return;
  }
  if (!['validate', 'collect'].includes(command)) fail(`Unknown command: ${command}.\n${usage()}`);
  const manifestPath = path.resolve(required(options, 'manifest'));
  const sourcePath = path.resolve(required(options, 'source'));
  const manifest = JSON.parse(await fs.readFile(manifestPath, 'utf8'));
  const sourceBytes = await fs.readFile(sourcePath);
  if (command === 'validate') {
    const facts = inspectGlb(sourceBytes); const validation = validateManifest(manifest, facts);
    console.log(JSON.stringify({ facts, validation }, null, 2));
    if (!validation.technical_pass) process.exitCode = 2;
  } else {
    const report = await collectAsset({ manifest, sourceBytes, root: path.resolve(options.root ?? DEFAULT_ROOT), sourcePath });
    console.log(JSON.stringify(report, null, 2));
    if (!report.validation.technical_pass) process.exitCode = 2;
  }
}

if (path.resolve(process.argv[1] ?? '') === fileURLToPath(import.meta.url)) main().catch((error) => { console.error(`tripo-bridge: ${error.message}`); process.exitCode = 1; });
