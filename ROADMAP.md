# Roadmap

Goal: Build a small third-person Tamer arena prototype while learning Unreal
Blueprints and Behavior Trees: one trainer directs allied creatures against
hostile AI, progressing from a visible chase loop to commands, combat, waves,
and a presentable playable slice. Blueprint is the primary learning surface;
C++ is introduced only after a Blueprint implementation proves the need.

## Cursor

- **Next action:** M3 (barrier) is IN PROGRESS at **M3-4D party
  availability/feedback**.
  M3-4C is owner-PIE/debugger-verified complete: all three allies receive E
  Follow and Q AttackTarget, autonomous FreeHunt acquires the hostile, Follow
  completion resumes FreeHunt without R, and AttackTarget death leaves
  `TargetActor=None`, `CommandTarget=None`, and `CommandState=FreeHunt`.
  `BPC_Health` inspection found only health subtraction/clamping and an
  `IsDead` return, with no dispatcher. `BTT_AttackTarget` currently runs
  `Destroy Actor` for every dead target, while
  `BP_LearningAI.ReceiveTamerDamage` only forwards the component outputs.
  M3-4D-1 inspection is complete. Target-side down-state, 8-second timer, full
  health restoration, unhide, collision restore, and `IsDown` clear are
  visibly authored. Trainer-relative teleport and Brain restart are also
  visibly authored. The Hostile/Allied death split now exists, and its
  `Finish Execute` values, Cast failures, and Neutral terminal path are now
  visibly corrected. Collision-disabled downed actors are now filtered from
  FreeHunt acquisition. Allied revival is owner-PIE-confirmed working. The
  latest PIE log emits only `[BPC_Party] 1`, so next reconcile three-member
  registration, verify no duplication across revival, and add simple feedback.
- **Post-prototype experiment (D-0015):** after M5/playable-slice completion,
  build a minimal optional enemy-Trainer king-capture mode and playtest whether
  it is fun enough to replace, coexist with, or be removed from the main loop.
  Do not expand the current M3–M5 scope for it.
- **Non-blocking residual:** the older log reported no persistent
  `RecastNavMesh` instance. M3 movement PIE passed, but still confirm green
  `NavMeshBoundsVolume` coverage (`P`) as M0 hardening.
- **Daily cursor:** Day 4 (`2026-07-25`), recorded in
  `docs/devlog/day-04-2026-07-25.md`.
- Open decisions at start target: 0 (pre-answer everything in
  `DECISIONS.md` during PLANNING).

## Milestones

| ID | Title | Depends on | Complexity | Status |
|---|---|---|---|---|
| M0 | Blueprint lab baseline | — | simple | DONE (NavMesh hardening residual) |
| M1 | First Behavior Tree: detect, chase, idle | M0 | simple | DONE (PIE-verified) |
| M2 | Allied/hostile teams and attack loop | M1 | complex | DONE (attack loop PIE-verified) |
| M3 | Trainer commands and three-creature party | M2 | complex | IN PROGRESS (M3-4D revive PIE works; party/feedback gate pending) |
| M4 | Enemy variants, boss, and waves | M3 | complex | PLANNED |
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
