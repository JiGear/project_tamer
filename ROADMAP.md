# Roadmap

Goal: Build a small third-person Tamer arena prototype while learning Unreal
Blueprints and Behavior Trees: one trainer directs allied creatures against
hostile AI, progressing from a visible chase loop to commands, combat, waves,
and a presentable playable slice. Blueprint is the primary learning surface;
C++ is introduced only after a Blueprint implementation proves the need.

## Cursor

- **Next action:** M4 is **IN PROGRESS** at **M4-1A: derive
  `BP_EnemyMelee` and `BP_EnemyRanged` from `BP_LearningAI`**.
  M3-4C is owner-PIE/debugger-verified complete: all three allies receive E
  Follow and Q AttackTarget, autonomous FreeHunt acquires the hostile, Follow
  completion resumes FreeHunt without R, and AttackTarget death leaves
  `TargetActor=None`, `CommandTarget=None`, and `CommandState=FreeHunt`.
  `BPC_Health` inspection is complete. The target-side 8-second down/revive
  lifecycle, trainer-relative return, Brain restart, Allied/Hostile death
  split, and downed-target filtering are visibly authored. Allied revival is
  owner-PIE-confirmed working. On 2026-07-28 the owner corrected the third
  ally's map setup. The final PIE logs registration `1`, `2`, `3`, followed by
  authoritative `PartyMembers.Length=3`; compile-clean, combat-health feedback,
  down/revive, and non-duplication checks all pass.
- **Post-prototype experiment (D-0015):** after M5/playable-slice completion,
  build a minimal optional enemy-Trainer king-capture mode and playtest whether
  it is fun enough to replace, coexist with, or be removed from the main loop.
  Do not expand the current M3–M5 scope for it.
- **Non-blocking residual:** the older log reported no persistent
  `RecastNavMesh` instance. M3 movement PIE passed, but still confirm green
  `NavMeshBoundsVolume` coverage (`P`) as M0 hardening.
- **Daily cursor:** Day 6 (`2026-07-28`), recorded in
  `docs/devlog/day-06-2026-07-28.md`. M3 is complete; M4 step 1 is next.
- Open decisions at start target: 0 (pre-answer everything in
  `DECISIONS.md` during PLANNING).

## Milestones

| ID | Title | Depends on | Complexity | Status |
|---|---|---|---|---|
| M0 | Blueprint lab baseline | — | simple | DONE (NavMesh hardening residual) |
| M1 | First Behavior Tree: detect, chase, idle | M0 | simple | DONE (PIE-verified) |
| M2 | Allied/hostile teams and attack loop | M1 | complex | DONE (attack loop PIE-verified) |
| M3 | Trainer commands and three-creature party | M2 | complex | DONE (compile-clean and owner PIE-verified) |
| M4 | Enemy variants, boss, and waves | M3 | complex | IN PROGRESS (M4-1A enemy child variants) |
| M5 | UI, feedback, tuning, and playable slice | M4 | complex | PLANNED |

## Post-Prototype Experiments

- **EX-1 — Enemy Trainer king-capture mode (D-0015):** give the Hostile side
  a Trainer/king objective and end the match when either Trainer dies. Start
  without a fully mirrored enemy command system, then evaluate the mode through
  playtesting before promoting it into the main roadmap.

## Dependency DAG

`M0 → M1 → M2 → M3 → M4 → M5`. This is intentionally linear because
each stage is a learning exercise built on assets authored in the prior stage.
Documentation and repository preparation may run independently when a human
editor gate blocks the dependent product path (TD-001).
