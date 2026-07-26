#!/usr/bin/env node
import fs from 'node:fs/promises';
import path from 'node:path';
import process from 'node:process';
import { fileURLToPath } from 'node:url';
import { spawnChecked } from './runner-utils.mjs';

const HERE = path.dirname(fileURLToPath(import.meta.url));
const REPO_ROOT = path.resolve(HERE, '../..');
const ASSETS_ROOT = process.env.ASSET_PIPELINE_ASSETS_ROOT
  ? path.resolve(process.env.ASSET_PIPELINE_ASSETS_ROOT)
  : path.join(HERE, 'assets');
const STAGES = ['prompt', 'image', 'gate1', 'tripo', 'model3d', 'cleanup', 'rig', 'import', 'approve'];
const modules = Object.fromEntries(await Promise.all(['prompt', 'gate', 'model3d', 'cleanup', 'rig', 'import'].map(async (name) => [name === 'gate' ? 'gate1' : name, await import(`./stages/${name}.mjs`)])));

function usage() { return `Usage:\n  node tools/asset-pipeline/runner.mjs run <specfile> [--from <stage>] [--to <stage>] [--confirm gate1] [--approve-tripo] [--approve]\n  node tools/asset-pipeline/runner.mjs status [<ID>]\n  node tools/asset-pipeline/runner.mjs list`; }
function parseArgs(values) { const [command, ...rest] = values; const positional = []; const options = {}; for (let i = 0; i < rest.length; i += 1) { if (!rest[i].startsWith('--')) { positional.push(rest[i]); continue; } const key = rest[i].slice(2); if (['approve-tripo', 'approve'].includes(key)) options[key] = true; else { const value = rest[++i]; if (!value || value.startsWith('--')) throw new Error(`Missing value for --${key}`); options[key] = value; } } return { command, positional, options }; }
async function readJson(filePath, fallback) { try { return JSON.parse(await fs.readFile(filePath, 'utf8')); } catch (error) { if (error.code === 'ENOENT' && fallback !== undefined) return fallback; throw new Error(`Invalid JSON at ${filePath}: ${error.message}`); } }
async function exists(filePath) { return fs.access(filePath).then(() => true).catch(() => false); }
async function writeJson(filePath, value) { await fs.mkdir(path.dirname(filePath), { recursive: true }); await fs.writeFile(filePath, `${JSON.stringify(value, null, 2)}\n`, 'utf8'); }
function validateSpec(spec) { for (const field of ['id', 'category', 'team', 'features']) if (!spec[field] || typeof spec[field] !== 'string') throw new Error(`Spec requires string "${field}".`); if (!['ally', 'enemy', 'boss'].includes(spec.team)) throw new Error('Spec team must be ally, enemy, or boss.'); }
async function updateTracker() { await fs.mkdir(ASSETS_ROOT, { recursive: true }); const rows = []; for (const entry of await fs.readdir(ASSETS_ROOT, { withFileTypes: true })) { if (!entry.isDirectory()) continue; const state = await readJson(path.join(ASSETS_ROOT, entry.name, 'state.json'), null); if (state) rows.push({ id: entry.name, category: state.category ?? '-', team: state.team ?? '-', stage: state.stage, updatedAt: state.updatedAt }); } rows.sort((a, b) => a.id.localeCompare(b.id)); await writeJson(path.join(ASSETS_ROOT, 'tracker.json'), rows); const markdown = ['| ID | category | team | stage | updated |', '| --- | --- | --- | --- | --- |', ...rows.map((row) => `| ${row.id} | ${row.category} | ${row.team} | ${row.stage} | ${row.updatedAt} |`)]; await fs.writeFile(path.join(ASSETS_ROOT, 'tracker.md'), `${markdown.join('\n')}\n`, 'utf8'); }
async function updateState(statePath, state, stage) { state.stage = stage; state.updatedAt = new Date().toISOString(); await writeJson(statePath, state); await updateTracker(); }
function context(spec, style, config, assetDir) { return { spec, style, config, repoRoot: REPO_ROOT, assetGenPath: path.join(REPO_ROOT, 'tools', 'asset-gen', 'gen.mjs'), cleanupScript: path.join(HERE, 'blender', 'cleanup.py'), importScript: path.join(HERE, 'ue', 'import_asset.py'), ueDestination: `/Game/Tamer/Art/Creatures/${spec.id}`, paths: { prompt: path.join(assetDir, 'prompt.txt'), concept: path.join(assetDir, 'concept.png'), silhouette: path.join(assetDir, 'silhouette.png'), gateReport: path.join(assetDir, 'gate1-report.json'), model: path.join(assetDir, 'model.glb'), cleanFbx: path.join(assetDir, 'model_clean.fbx'), riggedFbx: path.join(assetDir, 'model_rigged.fbx'), rigNote: path.join(assetDir, 'MANUAL_RIG_NEEDED.txt') } }; }
function manual(message) { console.log(message); return 'manual'; }
async function runPipeline(specFile, options) {
  const spec = await readJson(path.resolve(specFile)); validateSpec(spec); const style = await readJson(path.join(HERE, 'style.config.json')); if (!style.categories?.[spec.category]) throw new Error(`style.config.json has no category "${spec.category}".`); const config = await readJson(path.join(HERE, 'runner.config.json'), {}); const assetDir = path.join(ASSETS_ROOT, spec.id); await fs.mkdir(assetDir, { recursive: true }); const statePath = path.join(assetDir, 'state.json'); const state = await readJson(statePath, { stage: 'pending', done: [], category: spec.category, team: spec.team }); state.category = spec.category; state.team = spec.team; const ctx = context(spec, style, config, assetDir); const from = options.from ?? null; const to = options.to ?? null; if (from && !STAGES.includes(from)) throw new Error(`Unknown --from stage: ${from}`); if (to && !STAGES.includes(to)) throw new Error(`Unknown --to stage: ${to}`); let begin = from ? STAGES.indexOf(from) : 0;
  for (let index = begin; index < STAGES.length; index += 1) { const stage = STAGES[index];
    if (stage === 'gate1' && state.stage === 'awaiting-gate1-confirm' && !from) { if (options.confirm !== 'gate1') return manual(`MANUAL gate1 confirmation: inspect\n  ${ctx.paths.silhouette}\nand ${ctx.paths.gateReport}\nThen rerun with --confirm gate1.`); state.done = [...new Set([...state.done, stage])]; await updateState(statePath, state, 'tripo'); if (to === stage) return; continue; }
    const complete = state.done.includes(stage); if (complete && !from) continue;
    if (stage === 'image' && !await exists(ctx.paths.concept)) { await updateState(statePath, state, 'awaiting-image'); return manual(`MANUAL Midjourney image: generate and select the PNG, then place it at\n  ${ctx.paths.concept}\nThen rerun the same command.`); }
    if (stage === 'tripo') { if (!options['approve-tripo']) { await updateState(statePath, state, 'awaiting-tripo-approval'); return manual(`MANUAL Tripo approval: review the selected concept and expected credit cost.\nNo Tripo API key has been read and no request has been sent.\nTo spend Tripo credits, rerun with --approve-tripo.`); } state.done = [...new Set([...state.done, stage])]; await updateState(statePath, state, 'model3d'); if (to === stage) { console.log('Stopped at requested --to tripo.'); return; } continue; }
    if (stage === 'rig' && state.stage === 'awaiting-rig' && !await exists(ctx.paths.riggedFbx)) return manual(`MANUAL rig: create the rigged FBX at\n  ${ctx.paths.riggedFbx}\nThen rerun the same command.`);
    if (stage === 'approve') { if (!options.approve) { await updateState(statePath, state, 'awaiting-approval'); return manual(`MANUAL approval: check ${ctx.ueDestination} in Unreal viewport/PIE. When accepted, rerun with --approve.`); } }
    if (modules[stage]) { const result = await modules[stage].run(ctx); if (stage === 'rig' && result.manual && !await exists(ctx.paths.riggedFbx)) { state.done = [...new Set([...state.done, stage])]; await updateState(statePath, state, 'awaiting-rig'); return manual(`MANUAL rig needed: read\n  ${ctx.paths.rigNote}\nCreate ${ctx.paths.riggedFbx}, then rerun.`); } }
    if (stage === 'gate1') { await updateState(statePath, state, 'awaiting-gate1-confirm'); return manual(`MANUAL gate1 confirmation: inspect\n  ${ctx.paths.silhouette}\nand rerun with --confirm gate1.`); }
    state.done = [...new Set([...state.done, stage])]; const next = STAGES[index + 1] ?? 'approved'; await updateState(statePath, state, stage === 'prompt' ? 'awaiting-image' : next);
    if (to === stage) { console.log(`Stopped at requested --to ${stage}.`); return; }
  }
  console.log(`${spec.id}: approved.`);
}
async function status(id) { const tracker = await readJson(path.join(ASSETS_ROOT, 'tracker.json'), []); for (const row of tracker.filter((row) => !id || row.id === id)) console.log(`${row.id}\t${row.stage}\t${row.updatedAt}`); if (id && !tracker.some((row) => row.id === id)) console.log(`${id}\t(no state)`); }
async function list() { const specs = await fs.readdir(path.join(HERE, 'specs')); for (const spec of specs.filter((name) => name.endsWith('.json')).sort()) console.log(path.join('tools/asset-pipeline/specs', spec)); }
const { command, positional, options } = parseArgs(process.argv.slice(2));
try { if (command === 'run' && positional.length === 1) await runPipeline(positional[0], options); else if (command === 'status' && positional.length <= 1) await status(positional[0]); else if (command === 'list' && positional.length === 0) await list(); else throw new Error(usage()); } catch (error) { console.error(`asset-pipeline: ${error.message}`); process.exitCode = 1; }
