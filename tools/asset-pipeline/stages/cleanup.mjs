import { spawnChecked, requiredConfig } from '../runner-utils.mjs';

export async function run(ctx) {
  const blenderExe = requiredConfig(ctx.config, 'blenderExe');
  await spawnChecked(blenderExe, ['--background', '--python', ctx.cleanupScript, '--', '--input', ctx.paths.model, '--output', ctx.paths.cleanFbx, '--tri-target', String(ctx.config.triTarget ?? 12000)], ctx.repoRoot);
  return {};
}
