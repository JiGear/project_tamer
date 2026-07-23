# M3 — Trainer Commands and Party

## Objective

Build a three-creature allied party and learn how player commands change
Blackboard state and interrupt autonomous Behavior Tree branches.

## Owned paths

- `Unreal/Content/Tamer/AI/**`
- `Unreal/Content/Tamer/Commands/**`
- `Unreal/Content/Tamer/Characters/**`
- `Unreal/Content/Tamer/UI/**`
- `Unreal/Content/Tamer/Maps/**`

## Steps

1. Define Free Hunt, Attack Target, and Follow command states.
2. Send commands from the trainer Blueprint to registered allies.
3. Add command keys and priority branches to the Blackboard/BT.
4. Add three allies, simple command feedback, death, and timed revive.

### Current flow decomposition

- **M3-4A — command data contract:** command enum and Blackboard
  `CommandState` / `CommandTarget`.
- **M3-4B — trainer/party command writers:** register the party and write enum
  and object command values to allied Blackboards. **Owner-accepted for
  progression under D-0013; final M3 PIE gate remains.**
- **M3-4C — command-aware behavior:** update `BTS_FindPlayer` and
  `BT_LearningAI` so Follow and commanded Attack Target interrupt Free Hunt.
  **Graphs and Q/E/R input authored; E Follow delivery is owner-PIE-confirmed
  for all three allies, and autonomous FreeHunt attack is owner-PIE-confirmed.
  Follow completion automatically resumes FreeHunt without R. AttackTarget PIE
  delivery is also owner-PIE-confirmed; its invalid/dead-target automatic
  return is owner-debugger-confirmed. **M3-4C complete.**
- **M3-4D — party availability/feedback:** death, timed revive, and command
  feedback after M3-4C PIE verification.

## Definition of Done

- `[human·PIE]` Run Free Hunt. Expected: three allies independently choose
  valid hostile targets.
- `[human·PIE]` Issue Attack Target. Expected: all living allies switch to the
  commanded actor promptly.
- `[human·PIE]` Issue Follow. Expected: combat pursuit aborts and allies regroup.
- `[human·PIE]` Kill one ally. Expected: it becomes unavailable and revives
  after the configured delay without duplicating party membership.

## Evidence

- 2026-07-22/23 owner-authored foundation assets verified on disk:
  `E_TamerCommand`, `BP_Trainer`, `BPC_Party`, and `BPC_Command`.
- Three latest PIE starts each emitted `[BPC_Party] 1`, `2`, and `3`, showing
  three registered entries during startup.
- `BPC_Command` had missing Blackboard `Key Name` compiler errors at
  00:52-00:53 KST. Later compiles at 00:54, 00:55, and 00:57 emitted no
  further compiler-error lines, followed by a final save at 00:59:10. The
  command behavior was subsequently verified through the 2026-07-24 PIE
  evidence below.
- `BPC_Command` asset strings include `IssueCommand`, `NewCommand`,
  `NewTarget`, `PartyMembers`, `CommandState`, `CommandTarget`,
  `SetValueAsEnum`, and `SetValueAsObject`. `BP_Trainer` proves ownership of
  `BPC_Party` and `BPC_Command`; the earlier `Follow` match was `FollowCamera`,
  not evidence of a command call. Current binary evidence does not show an
  `IssueCommand` invocation/input binding in the trainer. Therefore M3-4B is
  authored. The owner later supplied graph screenshots showing the party loop,
  Blackboard lookup, and enum/object write nodes, judged the flow working, and
  explicitly waived the remaining supplemental 4B verification for this
  transition (D-0013).
- On 2026-07-23, `BTS_FindPlayer` was saved with `CommandStateKey`,
  `CommandTargetKey`, enum switching, command-target reads, target writes, and
  Follow clearing. `BT_LearningAI` was saved with exclusive
  `CommandState == Follow`, `AttackTarget`, and `FreeHunt` branches and the
  owner supplied configuration screenshots. At that point graph authoring was
  complete but runtime checks remained;
  runtime hostile discovery and Q/E trainer input invocation were then
  owner-authored, followed by R manual FreeHunt reset.
- On 2026-07-24, the owner confirmed E Follow reaches all three allied
  creatures in PIE. `BPC_Command.IssueCommand` had its `Return Node` on the
  loop-body write chain, terminating after the first member; reconnecting
  `For Each Loop with Break.Completed` to `Return Node` fixed party-wide
  delivery. This satisfies the command-broadcast portion of the Follow check,
  which was followed by the completion evidence below.
- The FreeHunt path was then changed from a fixed `Get Player Character`
  candidate to `Get All Actors with Interface(BPI_TeamAgent)` plus team and
  radius filtering. The owner confirmed that allied attacks now work in PIE,
  satisfying the autonomous FreeHunt acquisition check.
- The owner then confirmed that E regroups all three allies and, after reaching
  the trainer, they automatically resume attacking the hostile without R. This
  satisfies the Follow completion and automatic FreeHunt restoration check.
- The owner confirmed that Q issued during Follow immediately redirects all
  three allies to the hostile, satisfying the AttackTarget interruption and
  party-delivery check.
- The post-death Behavior Tree debugger shows `TargetActor=None`,
  `CommandTarget=None`, `CommandState=FreeHunt`, and the fallback `Wait` active
  because no hostile remains. This satisfies D-0014 AttackTarget cleanup and
  completes M3-4C.
- M1 and M2 dependencies are owner PIE-verified complete. M3 as a whole remains
  in progress until all four human PIE checks above pass.
