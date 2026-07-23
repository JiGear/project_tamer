# Roadmap

Goal: Build a small third-person Tamer arena prototype while learning Unreal
Blueprints and Behavior Trees: one trainer directs allied creatures against
hostile AI, progressing from a visible chase loop to commands, combat, waves,
and a presentable playable slice. Blueprint is the primary learning surface;
C++ is introduced only after a Blueprint implementation proves the need.

## Cursor

- **Next action:** M3 (barrier) is IN PROGRESS at **M3-4C**. M3-4B was
  owner-accepted for progression under the one-transition D-0013 waiver:
  `E_TamerCommand`, Blackboard `CommandState`/`CommandTarget`, `BPC_Party`,
  and `BPC_Command.IssueCommand(NewCommand, NewTarget)` plus supplied graph
  screenshots. This does not replace the final M3 PIE gate. Now make
  `BTS_FindPlayer` honor command state/target, then add high-priority Follow and
  commanded Attack Target branches with Observer Aborts in `BT_LearningAI`.
  Compile/save and run `[사람·PIE]` Free Hunt / Attack Target / Follow checks.
  Only after that dependency passes, continue death/revive and feedback work.
- Residual M0 hardening (non-blocking): the latest log reports no persistent
  `RecastNavMesh` instance; add/size a `NavMeshBoundsVolume` in `L_TamerLab`
  and confirm green coverage (`P`) so chase MoveTo stays reliable.
- **Daily cursor:** Day 2 (`2026-07-23`), recorded in
  `docs/devlog/day-02-2026-07-23.md`.
- Open decisions at start target: 0 (pre-answer everything in
  `DECISIONS.md` during PLANNING).

## Milestones

| ID | Title | Depends on | Complexity | Status |
|---|---|---|---|---|
| M0 | Blueprint lab baseline | — | simple | DONE (NavMesh hardening residual) |
| M1 | First Behavior Tree: detect, chase, idle | M0 | simple | DONE (PIE-verified) |
| M2 | Allied/hostile teams and attack loop | M1 | complex | DONE (attack loop PIE-verified) |
| M3 | Trainer commands and three-creature party | M2 | complex | IN PROGRESS (M3-4B accepted; M3-4C active) |
| M4 | Enemy variants, boss, and waves | M3 | complex | PLANNED |
| M5 | UI, feedback, tuning, and playable slice | M4 | complex | PLANNED |

## Dependency DAG

`M0 → M1 → M2 → M3 → M4 → M5`. This is intentionally linear because
each stage is a learning exercise built on assets authored in the prior stage.
Documentation and repository preparation may run independently when a human
editor gate blocks the dependent product path (TD-001).
