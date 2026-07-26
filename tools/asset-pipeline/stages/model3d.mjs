import { spawnChecked } from '../runner-utils.mjs';

export async function run(ctx) {
  if (ctx.spec.threeD?.enabled === false) return { skipped: true, note: 'threeD.enabled is false' };
  const texture = ctx.spec.threeD?.tripo?.texture !== false;
  await spawnChecked(process.execPath, [ctx.assetGenPath, 'model', '--image', ctx.paths.concept, '--texture', String(texture), '--out', ctx.paths.model], ctx.repoRoot);
  return {};
}
