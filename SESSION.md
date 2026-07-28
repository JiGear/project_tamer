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
- PIE emitted `[BPC_Party] 1`, `2`, and `3` in each of the three latest runs,
  which is evidence that three party entries were registered. It is not yet
  evidence for the full M3 command/party DoD.
- `BPC_Party` contains actor discovery/registration but no SpawnActor path.
  The party members are level-placed `BP_LearningAI` actors registered at
  BeginPlay; guidance must not describe them as runtime-spawned.
- `BPC_Command` produced missing Blackboard `Key Name` compiler errors during
  intermediate compiles at 00:52-00:53 KST. Later compiles at 00:54, 00:55,
  and 00:57 emitted no further compiler-error lines, and the asset was finally
  saved at 00:59:10.
- Evidence-backed flow cursor: **M3-4C is complete; M3-4D core revive is
  owner-PIE-verified and its remaining party/feedback gate is next**.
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
- Daily continuity is recorded in `docs/devlog/`; the latest entry is
  `day-04-2026-07-25.md`.
- Active directive TD-001: stop only dependent paths at incomplete owner
  editor/PIE work; continue independent required preparation.
- D-0015 defers the enemy-Trainer king-capture idea until after the M5
  playable prototype. It will be tried as a minimal optional experiment and
  judged through playtesting; it does not change the active M3 scope.
- Work pauses for owner travel/schedule. The overall timeline may extend
  slightly; no scope or gate changed.

## Next Product Action

- M1, M2, and M3-4C are owner-PIE-confirmed. Continue **M3-4D**:
  1. `BPC_Health` inspection found a minimal clamp-and-return function with no
     dispatcher. `BTT_AttackTarget` then destroys every target when
     `IsDead=True`; `BP_LearningAI.ReceiveTamerDamage` is only a pass-through.
     M3-4D-1 is complete. The full target-side down/timer/teleport/restore/
     Brain-restart graph is visibly authored. The team death split is started,
     and its Allied/Hostile/Neutral success/failure terminal paths are now
     visibly correct. Collision-disabled downed actors are also visibly
     excluded from FreeHunt acquisition. The owner confirms Allied revival
     works in PIE.
  2. Reconcile the latest PIE log showing only `[BPC_Party] 1`, then confirm
     three members remain before and after revival without duplication.
  3. Add simple command/death/revive feedback and run the remaining M3 PIE gate.
- Estimated M3-4D functional-skeleton time: 55–70 minutes across six
  verification-sized chunks; allow 80–90 minutes if Blueprint type/event
  corrections are needed.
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
