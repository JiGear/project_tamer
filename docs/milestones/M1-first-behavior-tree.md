# M1 — First Behavior Tree

## Objective

Learn the complete Blueprint AI loop: Pawn + AIController + Blackboard +
Behavior Tree + Blueprint Task/Service. One dummy detects the player, chases
when detected, and idles when no target is available.

## Owned paths

- `Unreal/Content/Tamer/AI/**`
- `Unreal/Content/Tamer/Characters/**`
- `Unreal/Content/Tamer/Maps/**`

## Steps

1. Create `BP_LearningAI` and `BP_LearningAIController`.
2. Create `BB_LearningAI` with `TargetActor` and `HomeLocation`.
3. Create `BT_LearningAI` with Idle and Chase branches.
4. Create Blueprint Service `BTS_FindPlayer` and Task `BTT_ClearTarget`.
5. Use AI Debugging to inspect Blackboard and active branches during PIE.

## Definition of Done

- `[human·PIE]` Spawn the dummy outside detection range. Expected: Idle branch
  remains active for 5 seconds.
- `[human·PIE]` Enter detection range. Expected: `TargetActor` becomes the
  player and Move To runs toward it.
- `[human·PIE]` Leave/reset the target. Expected: the tree returns to Idle.
- `[human·PIE]` Press `'` and select the AI pawn. Expected: active BT branch
  and Blackboard values are visible with no repeated runtime errors.

## Evidence

Pending M0.
