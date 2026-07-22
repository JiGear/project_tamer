# Roadmap

Goal: Build a small third-person Tamer arena prototype while learning Unreal
Blueprints and Behavior Trees: one trainer directs allied creatures against
hostile AI, progressing from a visible chase loop to commands, combat, waves,
and a presentable playable slice. Blueprint is the primary learning surface;
C++ is introduced only after a Blueprint implementation proves the need.

## Cursor

- **Next action:** M0 owner gate — make the empty map visible, replace the
  accidental TriggerBox with PlayerStart, and verify movement in PIE in
  `L_TamerLab`, then confirm the template pawn can move for 10 seconds in PIE.
  Independent work may continue under TD-001, but NavMesh/M1 do not begin until
  this gate is confirmed.
- Open decisions at start target: 0 (pre-answer everything in
  `DECISIONS.md` during PLANNING).

## Milestones

| ID | Title | Depends on | Complexity | Status |
|---|---|---|---|---|
| M0 | Blueprint lab baseline | — | simple | IN PROGRESS |
| M1 | First Behavior Tree: detect, chase, idle | M0 | simple | PLANNED |
| M2 | Allied/hostile teams and attack loop | M1 | complex | PLANNED |
| M3 | Trainer commands and three-creature party | M2 | complex | PLANNED |
| M4 | Enemy variants, boss, and waves | M3 | complex | PLANNED |
| M5 | UI, feedback, tuning, and playable slice | M4 | complex | PLANNED |

## Dependency DAG

`M0 → M1 → M2 → M3 → M4 → M5`. This is intentionally linear because
each stage is a learning exercise built on assets authored in the prior stage.
Documentation and repository preparation may run independently when a human
editor gate blocks the dependent product path (TD-001).
