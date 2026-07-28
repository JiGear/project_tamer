import fs from 'node:fs/promises';
import { spawnChecked } from '../runner-utils.mjs';

export async function run(ctx) {
  if (ctx.spec.requiresRig === false) return { skipped: true, note: 'Rigging is not required for this asset.' };
  const provider = ctx.config.autoRig?.provider ?? 'off';
  if (provider === 'off') {
    await fs.writeFile(ctx.paths.rigNote, 'Manual rig needed. Configure runner.config.json autoRig.provider and its command before enabling automatic rigging.\n', 'utf8');
    return { manual: true };
  }
  const command = ctx.config.autoRig?.command;
  if (!command) throw new Error(`autoRig.provider is "${provider}" but autoRig.command is empty. Configure the provider command and args, or set provider to "off".`);
  const args = (ctx.config.autoRig.args ?? ['{input}', '{output}']).map((value) => String(value).replaceAll('{input}', ctx.paths.cleanFbx).replaceAll('{output}', ctx.paths.riggedFbx));
  await spawnChecked(command, args, ctx.repoRoot);
  await fs.access(ctx.paths.riggedFbx).catch(() => { throw new Error(`Auto-rig command completed but did not create ${ctx.paths.riggedFbx}`); });
  return {};
}
