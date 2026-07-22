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

- 2026-07-22/23 owner-authored assets verified on disk:
  `BP_LearningAIController`, `BP_LearningAI`, `BB_LearningAI`,
  `BT_LearningAI`, and `BTS_FindPlayer`.
- The latest editor log records saves/compiles for the AI pawn and Blackboard,
  but the M1 idle/chase/return and AI-debugger PIE checks remain pending.
- M0 still blocks formal M1 completion because no RecastNavMesh instance was
  present in the latest PIE runs.
