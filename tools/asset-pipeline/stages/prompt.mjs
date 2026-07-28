import fs from 'node:fs/promises';

export async function run(ctx) {
  const category = ctx.style.categories[ctx.spec.category];
  if (!category) throw new Error(`Unknown category: ${ctx.spec.category}`);
  const marking = ctx.style.teamColors[ctx.spec.team] ?? category.marking;
  if (!marking) throw new Error(`Unknown team: ${ctx.spec.team}`);
  const parts = [category.subj, ctx.spec.features, marking, category.silhouette];
  const threeDGuide = category.td === true ? ctx.style.td : typeof category.td === 'string' ? category.td : '';
  if (ctx.spec.threeD?.enabled !== false && threeDGuide) parts.push(threeDGuide);
  parts.push(ctx.style.masterSuffix);
  let prompt = parts.filter(Boolean).join(', ');
  prompt += ` --ar ${ctx.spec.ar ?? category.ar}`;
  if (ctx.style.sref) prompt += ` --sref ${ctx.style.sref} --sw 100`;
  if (ctx.spec.negatives) prompt += ` --no ${ctx.spec.negatives}`;
  await fs.writeFile(ctx.paths.prompt, `${prompt}\n`, 'utf8');
  console.log(prompt);
  return { prompt };
}
