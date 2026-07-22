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
  further compiler-error lines, followed by a final save at 00:59:10. A fresh
  compile and the Free Hunt / Attack Target / Follow PIE checks remain pending.
- This is early implementation evidence, not completion; M2 remains a
  dependency.
