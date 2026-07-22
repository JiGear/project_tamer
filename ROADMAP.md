# Roadmap

Goal: Build a small third-person Tamer arena prototype while learning Unreal
Blueprints and Behavior Trees: one trainer directs allied creatures against
hostile AI, progressing from a visible chase loop to commands, combat, waves,
and a presentable playable slice. Blueprint is the primary learning surface;
C++ is introduced only after a Blueprint implementation proves the need.

## Cursor

- **Next action:** M3 (barrier) is IN PROGRESS. Party/command Blueprint
  components are authored (`BPC_Party`, `BPC_Command`, `E_TamerCommand`); the
  owner has PIE-verified the detect→chase→melee-attack loop (M1–M2). Remaining
  M3 owner work, each with a `[사람·PIE]` check: defeat flow (`WBP_Defeat` +
  GameMode `EndRun`), 8s revive VFX/flow, command input wiring (Q/E/R instant),
  and the enemy trainer-aggro tension. No UI/Widget assets exist yet — that is
  the first M3 gap.
- Residual M0 hardening (non-blocking): the latest log reports no persistent
  `RecastNavMesh` instance; add/size a `NavMeshBoundsVolume` in `L_TamerLab`
  and confirm green coverage (`P`) so chase MoveTo stays reliable.
- Open decisions at start target: 0 (pre-answer everything in
  `DECISIONS.md` during PLANNING).

## Milestones

| ID | Title | Depends on | Complexity | Status |
|---|---|---|---|---|
| M0 | Blueprint lab baseline | — | simple | DONE (NavMesh hardening residual) |
| M1 | First Behavior Tree: detect, chase, idle | M0 | simple | DONE (PIE-verified) |
| M2 | Allied/hostile teams and attack loop | M1 | complex | DONE (attack loop PIE-verified) |
| M3 | Trainer commands and three-creature party | M2 | complex | IN PROGRESS (party built; UI/revive/aggro pending) |
| M4 | Enemy variants, boss, and waves | M3 | complex | PLANNED |
| M5 | UI, feedback, tuning, and playable slice | M4 | complex | PLANNED |

## Dependency DAG

`M0 → M1 → M2 → M3 → M4 → M5`. This is intentionally linear because
each stage is a learning exercise built on assets authored in the prior stage.
Documentation and repository preparation may run independently when a human
editor gate blocks the dependent product path (TD-001).
