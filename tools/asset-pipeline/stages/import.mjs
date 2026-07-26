import fs from 'node:fs/promises';
import { spawnChecked, requiredConfig } from '../runner-utils.mjs';

export async function run(ctx) {
  const ueEditorExe = requiredConfig(ctx.config, 'ueEditorExe');
  const uproject = requiredConfig(ctx.config, 'uproject');
  const unifiedMaterial = requiredConfig(ctx.config, 'unifiedMaterial');
  const input = await fs.access(ctx.paths.riggedFbx).then(() => ctx.paths.riggedFbx).catch(() => ctx.paths.cleanFbx);
  await spawnChecked(ueEditorExe, [uproject, '-run=pythonscript', `-script=${ctx.importScript}`, `-AssetPipelineInput=${input}`, `-AssetPipelineDestination=${ctx.ueDestination}`, `-AssetPipelineMaterial=${unifiedMaterial}`, `-AssetPipelineTeam=${ctx.spec.team}`, '-unattended', '-nop4'], ctx.repoRoot);
  return {};
}
