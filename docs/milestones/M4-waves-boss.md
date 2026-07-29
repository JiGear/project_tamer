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

M3 completed on 2026-07-28 with compile-clean and owner PIE evidence. M4-1
through M4-3 are authored and owner-PIE-verified: shared-parent melee/ranged
variants use `E_TamerAttackMode`, ranged attacks run through the ranged BT
branch, and `BP_EnemyBoss` changes once to `PhaseTwo`/Ranged at 50% health.

M4-4 owns `ST_TamerWaveRow`, `DT_TamerWaves`, four level-placed
`BP_WaveSpawnPoint` actors, and `BP_WaveManager`. The owner verified Wave1,
Wave2, and Wave3 compositions, automatic clear/progression, and final
`Victory` on 2026-07-29. On 2026-07-30 the match-end Boolean guard and
`EndDefeat` event were graph-inspected as authored. `BP_Trainer` now routes its
existing `ReceiveTamerDamage`/`BPC_Health` death result to the level-placed
`BP_WaveManager.EndDefeat`. Owner PIE confirms `Defeat` and no later Wave
progression.

A self-target exclusion was added to `BTS_FindPlayer`; further investigation
is deferred under TD-003 unless self/same-team targeting recurs.

### Final evidence

- Head: `df3f9a17b05cc330223f54bae2496089fef398e7`
- `[CLI] Get-ChildItem Unreal/Content/Tamer/Enemies -Recurse -File`
  → exit 0; lists `BP_EnemyMelee`, `BP_EnemyRanged`, and `BP_EnemyBoss`.
- `[CLI] Get-ChildItem Unreal/Content/Tamer/Waves -Recurse -File`
  → exit 0; lists `ST_TamerWaveRow`, `DT_TamerWaves`,
  `BP_WaveSpawnPoint`, and `BP_WaveManager`.
- `[CLI] latest-PIE segment scan for Blueprint Runtime Error, Accessed None,
  Compiler Error`
  → exit 0; no matching error line; `[BP_WaveManager_C_1] Defeat` is present.
- `[human·PIE]` mixed melee/ranged behavior → passed.
- `[human·PIE]` one-time boss PhaseTwo/Ranged transition → passed.
- `[human·PIE]` Wave1→Wave2→Wave3→Victory → passed.
- `[human·PIE]` Trainer death→Defeat and no next Wave → passed.
