# Roadmap

Goal: Build a small third-person Tamer arena prototype while learning Unreal
Blueprints and Behavior Trees: one trainer directs allied creatures against
hostile AI, progressing from a visible chase loop to commands, combat, waves,
and a presentable playable slice. Blueprint is the primary learning surface;
C++ is introduced only after a Blueprint implementation proves the need.

## Cursor

- **Next action:** M4 is **DONE**. Begin **M5 step 1: add the minimum readable
  health, command, wave, boss, Victory, and Defeat UI contract**.
  M4-1A through M4-3 are owner-PIE-verified: shared-parent melee/ranged enemies
  run the existing BT contract, the ranged branch attacks successfully, and
  the boss changes once from `PhaseOne`/Melee to `PhaseTwo`/Ranged at 50%
  health. M4-4 wave data, four spawn points, the wave manager, mixed enemy
  spawning, alive-enemy counting, wave-clear polling, and automatic
  Wave1→Wave2→Wave3 progression are authored. On 2026-07-29 the owner verified
  the full sequence reaches `Victory`. On 2026-07-30 the match-end guard was
  graph-inspected in `SpawnNextEnemy`, `CheckWaveClear`, `Victory`, and
  `EndDefeat`. The Trainer damage path now calls `EndDefeat`; owner PIE
  confirms `Defeat` and no subsequent Wave progression. The latest PIE segment
  contains no Blueprint runtime, Accessed None, or compiler error.
- **Post-prototype experiment (D-0015):** after M5/playable-slice completion,
  build a minimal optional enemy-Trainer king-capture mode and playtest whether
  it is fun enough to replace, coexist with, or be removed from the main loop.
  Do not expand the current M3–M5 scope for it.
- **Non-blocking residual:** the older log reported no persistent
  `RecastNavMesh` instance. M3 movement PIE passed, but still confirm green
  `NavMeshBoundsVolume` coverage (`P`) as M0 hardening.
- **Daily cursor:** Day 8 (`2026-07-30`). Day 7 records M4 enemy variants,
  boss phases, waves, and the owner-verified Victory flow. Day 8 starts at the
  Trainer-death Defeat connection.
- Open decisions at start target: 0 (pre-answer everything in
  `DECISIONS.md` during PLANNING).

## Milestones

| ID | Title | Depends on | Complexity | Status |
|---|---|---|---|---|
| M0 | Blueprint lab baseline | — | simple | DONE (NavMesh hardening residual) |
| M1 | First Behavior Tree: detect, chase, idle | M0 | simple | DONE (PIE-verified) |
| M2 | Allied/hostile teams and attack loop | M1 | complex | DONE (attack loop PIE-verified) |
| M3 | Trainer commands and three-creature party | M2 | complex | DONE (compile-clean and owner PIE-verified) |
| M4 | Enemy variants, boss, and waves | M3 | complex | DONE (Victory/Defeat owner-PIE-verified) |
| M5 | UI, feedback, tuning, and playable slice | M4 | complex | PLANNED |

## Post-Prototype Experiments

- **EX-1 — Enemy Trainer king-capture mode (D-0015):** give the Hostile side
  a Trainer/king objective and end the match when either Trainer dies. Start
  without a fully mirrored enemy command system, then evaluate the mode through
  playtesting before promoting it into the main roadmap.

## M5 Polish Notes

- On Defeat, stop the Behavior Tree/AI logic of already spawned units rather
  than only blocking new spawns and wave polling.
- Play a Trainer death animation, then hide or remove the defeated character.
- Preserve the current one-shot match-end guard so Victory and Defeat cannot
  both complete.

## Dependency DAG

`M0 → M1 → M2 → M3 → M4 → M5`. This is intentionally linear because
each stage is a learning exercise built on assets authored in the prior stage.
Documentation and repository preparation may run independently when a human
editor gate blocks the dependent product path (TD-001).
