# SPEC-R2-2 — Type Chart (속성 상성)

Source of truth: `DT_TypeChart`; Notion **"코어 시스템 상세"** §3.
Scope: apply element multipliers in the damage path. Art excluded. Schedule: 2주
aggressive.

## Context / reuse
Single choke point = the shared damage application (`BPC_Health` / damage
interface). Element from `S_MonsterRow` on both sides.

## Tasks
1. **Damage hook** — in damage application, look up `DT_TypeChart` by
   (attacker element, defender element) → multiplier (1.5 / 0.75 / 1.0 default);
   multiply final damage.
2. **Element source** — read attacker/defender `Element` from `S_MonsterRow`
   (or the spawned monster's cached row).
3. **Feedback** — floating `효과적`/`비효과적` text (placeholder) + color tint.

## DoD (PIE)
Fire→Grass = ×1.5, Fire→Water = ×0.75, same/neutral = ×1.0; verify via the
damage log and on-screen feedback.

## Notes
One choke point only; reuse existing damage flow; unreal-mcp per D-0016.
