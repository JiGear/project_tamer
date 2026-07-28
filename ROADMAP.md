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
  Next, inspect `/Game/Tamer/Combat/BPC_Health`, then implement allied
  down-state, 8-second revive, and simple feedback without duplicating party
  membership.
- **Non-blocking residual:** the older log reported no persistent
  `RecastNavMesh` instance. M3 movement PIE passed, but still confirm green
  `NavMeshBoundsVolume` coverage (`P`) as M0 hardening.
- **Daily cursor:** Day 4 (`2026-07-26`), recorded in
  `docs/devlog/day-04-2026-07-26.md`. Independent art tooling is verified;
  the product cursor remains M3-4D-1.
- Open decisions at start target: 0 (pre-answer everything in
  `DECISIONS.md` during PLANNING).

## Milestones

| ID | Title | Depends on | Complexity | Status |
|---|---|---|---|---|
| M0 | Blueprint lab baseline | — | simple | DONE (NavMesh hardening residual) |
| M1 | First Behavior Tree: detect, chase, idle | M0 | simple | DONE (PIE-verified) |
| M2 | Allied/hostile teams and attack loop | M1 | complex | DONE (attack loop PIE-verified) |
| M3 | Trainer commands and three-creature party | M2 | complex | IN PROGRESS (M3-4C complete; M3-4D next) |
| M4 | Enemy variants, boss, and waves | M3 | complex | PLANNED |
| M5 | UI, feedback, tuning, and playable slice | M4 | complex | PLANNED |

## Dependency DAG

`M0 → M1 → M2 → M3 → M4 → M5`. This is intentionally linear because
each stage is a learning exercise built on assets authored in the prior stage.
Documentation and repository preparation may run independently when a human
editor gate blocks the dependent product path (TD-001).
