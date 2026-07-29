# M4 — Enemy Variants, Boss, and Waves

## Objective

Reuse the learned BT architecture for melee and ranged enemies, a phased boss,
and a data-driven arena wave sequence.

## Complexity

`complex`

## Owned paths

- `Unreal/Content/Tamer/AI/**`
- `Unreal/Content/Tamer/Combat/**`
- `Unreal/Content/Tamer/Enemies/**`
- `Unreal/Content/Tamer/Waves/**`
- `Unreal/Content/Tamer/UI/**`
- `Unreal/Content/Tamer/Maps/**`

## Steps

1. **M4-1A — shared enemy children:** derive `BP_EnemyMelee` and
   `BP_EnemyRanged` from `BP_LearningAI`, keep the existing controller/BT
   contract, and default both to `Hostile`.
2. **M4-1B — variant contract:** add the minimal attack-mode/range data needed
   to distinguish melee and ranged behavior without copying the entire parent.
3. **M4-2 — ranged behavior:** add a ranged-position/attack BT branch while
   preserving the existing melee path.
4. **M4-3 — boss phases:** derive a boss variant, add one phase threshold, and
   select a phase-two BT pattern exactly once.
5. **M4-4 — waves and match result:** create wave data, spawn points,
   progression, victory, and trainer-death defeat.

## Current Design Defaults

- `BP_LearningAI` remains the shared parent for Allied and Hostile creatures.
- M4 variants are Child Blueprints, not duplicated independent graphs.
- Both enemy variants initially reuse `BP_LearningAIController` and
  `BT_LearningAI`; ranged divergence is added only in M4-2.
- Prototype mannequin visuals remain acceptable until M5 presentation work.
- Enemy assets live under `/Game/Tamer/Enemies/**`.

## Definition of Done

- `[CLI]` `Get-ChildItem Unreal/Content/Tamer/Enemies -Recurse -File`
  → exits 0 and lists the authored melee, ranged, boss, and wave assets.
- `[CLI]` inspect the latest Unreal log for `Blueprint Runtime Error`,
  `Accessed None`, and `Compiler Error`
  → no matching M4 PIE error lines.
- `[human·PIE]` Run a mixed wave. Expected: melee closes distance while ranged
  enemies maintain a usable firing position.
- `[human·PIE]` Reduce boss health below its threshold. Expected: phase state
  changes once and the BT selects the phase-two pattern.
- `[human·PIE]` Clear all configured waves. Expected: each wave advances once
  and the final clear produces victory.
- `[human·PIE]` Kill the trainer. Expected: spawning stops and defeat occurs.

## Evidence

M3 completed on 2026-07-28 with compile-clean and owner PIE evidence. M4
execution started at M4-1A. `BP_EnemyMelee` and `BP_EnemyRanged` are authored
as `BP_LearningAI` children; `E_TamerAttackMode`, the inherited `AttackMode`
variable, Blackboard key, and controller-to-Blackboard initialization are
authored. A self-target exclusion was added to `BTS_FindPlayer`; further
investigation is deferred under TD-003 unless self/same-team targeting recurs.
