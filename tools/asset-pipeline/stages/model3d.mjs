import { spawnChecked } from '../runner-utils.mjs';

export async function run(ctx) {
  if (ctx.spec.threeD?.enabled === false) return { skipped: true, note: 'threeD.enabled is false' };
  const texture = ctx.spec.threeD?.tripo?.texture !== false;
  const tripo = ctx.spec.threeD?.tripo ?? {};
  if (tripo.multiview === 'auto') await spawnChecked(process.execPath, [ctx.assetGenPath, 'multiview', '--image', ctx.paths.concept, '--out-dir', ctx.paths.views, '--approve-paid'], ctx.repoRoot);
  const input = tripo.multiview === 'auto' ? ['--views-dir', ctx.paths.views] : ['--image', ctx.paths.concept];
  const quality = tripo.modelVersion ? ['--model-version', tripo.modelVersion] : [];
  await spawnChecked(process.execPath, [ctx.assetGenPath, 'model', ...input, '--texture', String(texture), ...quality, '--out', ctx.paths.model, '--approve-paid'], ctx.repoRoot);
  return {};
}
