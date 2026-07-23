# Session Handoff

## Current State

- Development started on 2026-07-22 for all planned milestones.
- UE 5.8 Blueprint project exists at `Unreal/Unreal.uproject`; it currently has
  no C++ `Source/` module, by design.
- Direction is Blueprint-first and Behavior-Tree-learning-first (D-0009).
- Owner PIE confirmation (2026-07-23): the detect→chase→melee-attack loop runs
  in PIE, so M1 and M2 are owner-verified DONE. Development has reached the M3
  barrier (party composition built). The earlier M0-stage handoff was stale.
- M0 is functionally DONE with one residual hardening item: the current
  `L_TamerLab.umap` is 46,799 bytes and the 2026-07-23 editor log records three
  clean map checks plus three PIE sessions, but PIE still reports no
  `RecastNavMesh` instance — add/size a `NavMeshBoundsVolume` so chase MoveTo
  stays reliable. This residual is now a blocking prerequisite for M3-4C
  movement PIE.
- The owner created 16 Tamer assets through Blueprint-first work:
  - M1 foundation: learning AI pawn/controller, Blackboard, Behavior Tree, and
    find-player service.
  - M2 foundation: team enum/interface, damage interface, health component,
    attack task, and Tamer game mode.
  - M3 foundation: command enum, trainer Blueprint, party component, and
    command component.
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
- Evidence-backed flow cursor: **M3-4B is owner-accepted for progression under
  D-0013; M3-4C is active**. `E_TamerCommand`, Blackboard
  `CommandState`/`CommandTarget`, party registration, and
  `BPC_Command.IssueCommand(NewCommand, NewTarget)` exist. The saved
  screenshots show the party loop, controller/Blackboard access, and enum/object
  writes. Supplemental 4B runtime validation was explicitly waived only for
  this transition; this is not the final M3 PIE sign-off. `BT_LearningAI` and
  `BTS_FindPlayer` have now been updated and saved for M3-4C.
- M3-4C authored evidence (2026-07-23): `BTS_FindPlayer` contains
  `CommandStateKey`, `CommandTargetKey`, enum switching, command-target object
  reads, target writes, and Follow clearing. `BT_LearningAI` contains exclusive
  `CommandState == Follow`, `AttackTarget`, and `FreeHunt` branches. Trainer
  runtime hostile discovery plus Q AttackTarget, E Follow, and R manual
  FreeHunt input invocation are now owner-authored; D-0014 automatic return
  plus the three command PIE checks remain.
- M3-4C PIE evidence (2026-07-24): the owner confirmed that pressing E makes
  all three allied `BP_LearningAI` actors follow the trainer. The delivery bug
  was an early `Return Node` inside `BPC_Command.IssueCommand`'s
  `For Each Loop with Break`; moving return to the loop's `Completed` path
  allowed all three party members to receive the command. Follow completion
  back to FreeHunt and autonomous FreeHunt target selection remain pending.
- The owner then confirmed that the revised FreeHunt interface-based candidate
  search produces allied attacks in PIE. FreeHunt autonomous target acquisition
  therefore passes; Follow completion back to FreeHunt and Q AttackTarget
  behavior remain pending.
- The owner subsequently confirmed that all three allies reach the trainer
  after E and then automatically resume hostile combat without R. Follow
  completion and its D-0014 return-to-FreeHunt path therefore pass. Q
  AttackTarget plus target-death/invalid return remain.
- Daily continuity is recorded in `docs/devlog/`; the latest entry is
  `day-02-2026-07-23.md`.
- Active directive TD-001: stop only dependent paths at incomplete owner
  editor/PIE work; continue independent required preparation.

## Next Product Action

- M1 and M2 are owner-PIE-confirmed done. Continue **M3-4C**:
  1. Run the remaining `[사람·PIE]` Attack Target check.
  2. Verify D-0014 invalid/dead AttackTarget automatically returns to FreeHunt.
- After M3-4C passes, continue the party death/revive and feedback items. Do not
  jump to `WBP_Defeat` before the command-aware service/BT dependency.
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
