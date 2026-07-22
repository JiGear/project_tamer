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

Pending M2.
