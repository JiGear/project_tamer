# Roadmap

Goal: Build a small third-person Tamer arena prototype while learning Unreal
Blueprints and Behavior Trees: one trainer directs allied creatures against
hostile AI, progressing from a visible chase loop to commands, combat, waves,
and a presentable playable slice. Blueprint is the primary learning surface;
C++ is introduced only after a Blueprint implementation proves the need.

## Cursor

- **Next action:** M3 (barrier) is IN PROGRESS at the **M3-4C input/PIE gate**.
  The command-aware `BTS_FindPlayer` and three exclusive
  Follow/AttackTarget/FreeHunt branches in `BT_LearningAI` are authored and
  saved. Trainer Q/E/R command inputs are now owner-authored. Before PIE,
  E Follow command delivery is now owner-PIE-confirmed for all three allies
  after removing the loop-body early return in `IssueCommand`. Allied FreeHunt
  target acquisition and attack are also owner-PIE-confirmed after switching
  to interface-based candidate iteration. Follow completion now also
  automatically returns to FreeHunt and resumes combat without R. Run the
  remaining `[사람·PIE]` Attack Target check and verify automatic return after
  target invalidation. M3-4B was
  owner-accepted for progression under the one-transition D-0013 waiver:
  `E_TamerCommand`, Blackboard `CommandState`/`CommandTarget`, `BPC_Party`,
  and `BPC_Command.IssueCommand(NewCommand, NewTarget)` plus supplied graph
  screenshots. This does not replace the final M3 PIE gate. Only after the
  command PIE dependency passes, continue death/revive and feedback work.
- **Current blocking prerequisite for M3 command PIE:** the latest log still
  reports no persistent `RecastNavMesh` instance. `BPC_Party` registers three
  already placed `BP_LearningAI` actors (`[BPC_Party] 1/2/3`) but does not
  spawn them. Add/size a `NavMeshBoundsVolume` in `L_TamerLab` and confirm
  green coverage (`P`) before judging Follow/chase movement.
- **Daily cursor:** Day 3 (`2026-07-24`), recorded in
  `docs/devlog/day-03-2026-07-24.md`.
- Open decisions at start target: 0 (pre-answer everything in
  `DECISIONS.md` during PLANNING).

## Milestones

| ID | Title | Depends on | Complexity | Status |
|---|---|---|---|---|
| M0 | Blueprint lab baseline | — | simple | DONE (NavMesh hardening residual) |
| M1 | First Behavior Tree: detect, chase, idle | M0 | simple | DONE (PIE-verified) |
| M2 | Allied/hostile teams and attack loop | M1 | complex | DONE (attack loop PIE-verified) |
| M3 | Trainer commands and three-creature party | M2 | complex | IN PROGRESS (M3-4C authored; input/PIE next) |
| M4 | Enemy variants, boss, and waves | M3 | complex | PLANNED |
| M5 | UI, feedback, tuning, and playable slice | M4 | complex | PLANNED |

## Dependency DAG

`M0 → M1 → M2 → M3 → M4 → M5`. This is intentionally linear because
each stage is a learning exercise built on assets authored in the prior stage.
Documentation and repository preparation may run independently when a human
editor gate blocks the dependent product path (TD-001).
