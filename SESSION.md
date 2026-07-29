# Session Handoff

## Current State

- Development started on 2026-07-22 for all planned milestones.
- UE 5.8 Blueprint project exists at `Unreal/Unreal.uproject`; it currently has
  no C++ `Source/` module, by design.
- Direction is Blueprint-first and Behavior-Tree-learning-first (D-0009).
- Owner PIE confirmation (2026-07-23): the detect→chase→melee-attack loop runs
  in PIE, so M1 and M2 are owner-verified DONE. Development has reached the M3
  barrier (party composition built). The earlier M0-stage handoff was stale.
- M0 is functionally DONE with one non-blocking residual hardening item: the current
  `L_TamerLab.umap` is 46,799 bytes and the 2026-07-23 editor log records three
  clean map checks plus three PIE sessions, but PIE still reports no
  `RecastNavMesh` instance — add/size a `NavMeshBoundsVolume` so chase MoveTo
  stays reliable. M3-4C movement PIE subsequently passed, so this remains a
  hardening check rather than a current blocker.
- The owner created at least 17 Tamer assets through Blueprint-first work:
  - M1 foundation: learning AI pawn/controller, Blackboard, Behavior Tree, and
    find-player service.
  - M2 foundation: team enum/interface, damage interface, health component,
    attack task, and Tamer game mode.
  - M3 foundation: command enum, trainer Blueprint, party component, and
    command component; M3-4C added `BTT_ReturnToFreeHunt`.
- An earlier PIE run emitted `[BPC_Party] 1`, `2`, and `3`, proving three
  party entries were once registered. The latest revive-build run emits only
  `[BPC_Party] 1`, so that older evidence does not satisfy the current
  three-member/non-duplication gate.
- `BPC_Party` contains actor discovery/registration but no SpawnActor path.
  The party members are level-placed `BP_LearningAI` actors registered at
  BeginPlay; guidance must not describe them as runtime-spawned.
- `BPC_Command` produced missing Blackboard `Key Name` compiler errors during
  intermediate compiles at 00:52-00:53 KST. Later compiles at 00:54, 00:55,
  and 00:57 emitted no further compiler-error lines, and the asset was finally
  saved at 00:59:10.
- Evidence-backed flow cursor: **M0–M4 are complete; M5 playable-slice UI and
  feedback are next**.
  `E_TamerCommand`, Blackboard
  `CommandState`/`CommandTarget`, party registration, and
  `BPC_Command.IssueCommand(NewCommand, NewTarget)` exist. The saved
  screenshots show the party loop, controller/Blackboard access, and enum/object
  writes. Supplemental 4B runtime validation was explicitly waived only for
  that transition; it did not waive the later M3-4C runtime checks, which now
  pass.
- M3-4C authored evidence: `BTS_FindPlayer` owns the command-key switch,
  interface-based opposite-team/radius target search, and stale-key cleanup;
  `BT_LearningAI` owns exclusive Follow, AttackTarget, and FreeHunt branches;
  `BTT_ReturnToFreeHunt` handles Follow completion; and `BP_Trainer` invokes
  Q/E/R commands.
- M3-4C owner PIE/debugger evidence (2026-07-24): E reaches all three allies;
  FreeHunt acquires/attacks the hostile; arriving at the trainer resumes
  FreeHunt without R; Q interrupts Follow for all three allies; and target
  death leaves `TargetActor=None`, `CommandTarget=None`, and
  `CommandState=FreeHunt`. The fallback `Wait` is expected when no hostile
  remains. **M3-4C is complete.**
- Daily continuity is recorded in `docs/devlog/`; Day 7 records the M4 enemy,
  boss, and wave implementation through owner-verified Victory. Day 8 starts
  with the authored match-end guard and the remaining Trainer-death Defeat
  connection.
- Active directive TD-001: stop only dependent paths at incomplete owner
  editor/PIE work; continue independent required preparation.
- TD-002 expired when the owner returned from travel; Unreal work is no longer
  paused by that temporary directive.
- D-0015 defers the enemy-Trainer king-capture idea until after the M5
  playable prototype. It does not change the active M3 scope.

## Next Product Action

- M0–M4 are complete. Begin M5:
  1. Define the minimum health, command, wave, boss, Victory, and Defeat UI.
  2. Add placeholder hit/death/revive/command feedback, including stopping
     already spawned AI on Defeat and playing/removing the Trainer death state.
  3. Tune the playable pass and add restart/replay.
- Non-blocking: add/size the `L_TamerLab` NavMeshBoundsVolume and confirm green
  coverage (`P`).

## Verification Snapshot

- Read-only check: `Unreal/Unreal.uproject` exists.
- Read-only check: `Unreal/Source` does not exist; this is acceptable under
  D-0009.
- `Get-ChildItem Unreal -Recurse -Filter L_TamerLab.umap -File` exited 0 and
  found `Unreal/Content/Tamer/maps/L_TamerLab.umap` (46,799 bytes,
  2026-07-23 00:24:19 KST).
- `Unreal/Saved/Logs/Unreal.log` records three `MapCheck` results with zero
  errors and zero warnings, and three matched PIE start/stop pairs at
  00:21-00:23 KST.
- The same log records `Unable to find RecastNavMesh instance`; M0 is
  functionally done but carries this NavMesh hardening item as residual.
- The authoritative asset/log inventory and archive evidence for this work
  session is recorded in the M0-M3 milestone evidence sections.
- `BTS_FindPlayer` saved at 16:19:09 and `BT_LearningAI` at 17:00:53 KST.
  Binary strings confirm the command keys, enum branches, Blackboard
  read/write operations, and all three Behavior Tree command conditions.
- 2026-07-24 owner PIE/debugger evidence supersedes binary-only inference:
  FreeHunt, party-wide E Follow, automatic Follow completion, party-wide Q
  AttackTarget, and dead-target cleanup all pass.
- 2026-07-25 latest PIE starts with `No blueprints needed recompiling`; the
  inspected log tail contains no Blueprint runtime/Accessed None error and the
  owner confirms Allied revival works. However, the same run logs only
  `[BPC_Party] 1`, so party-size/non-duplication remains explicitly open.
- 2026-07-28 reconciliation confirmed that the Unreal assets have no later
  timestamps than `L_TamerLab` at 2026-07-25 01:41:07 KST and the latest
  Unreal log is still the 2026-07-25 session. The merge-created older
  M3-4D-1 cursor was therefore stale and has been corrected from asset/log and
  owner-PIE evidence.
- 2026-07-28 owner visual PIE confirmation: three members exist at start; one
  ally downs and revives; three remain afterward with no fourth duplicate.
  Direct inspection of that session's log nevertheless finds only
  `[BPC_Party] 1` and `2`. This remains an evidence conflict, not a completed
  count gate.
- The same current PIE records `No blueprints needed recompiling`, emits
  `BTT_AttackTarget` health values, and contains no matched Blueprint runtime
  or Accessed None error in the inspected session evidence.
- 2026-07-28 18:22 KST final PIE records `No blueprints needed recompiling`,
  then `[BPC_Party] 1`, `2`, `3`, and final length `3`. The owner previously
  confirmed one ally downs/revives while the party remains three with no
  duplicate. This closes the final M3 gate.
- 2026-07-29/30 owner PIE verifies mixed melee/ranged waves, one-time boss
  PhaseTwo/Ranged transition, automatic Wave1→Wave2→Wave3 progression,
  `Victory`, and Trainer-death `Defeat` with no subsequent wave advancement.
  The latest inspected PIE segment contains no `Blueprint Runtime Error`,
  `Accessed None`, or `Compiler Error`.
