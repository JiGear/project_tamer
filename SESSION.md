# Session Handoff

## Current State

- Development started on 2026-07-22 for all planned milestones.
- UE 5.8 Blueprint project exists at `Unreal/Unreal.uproject`; it currently has
  no C++ `Source/` module, by design.
- Direction is Blueprint-first and Behavior-Tree-learning-first (D-0009).
- M0 is in progress. The original Intro to Unreal project was replaced. The new
  `Unreal/Content/Tamer/maps/L_TamerLab.umap` is verified on disk. Its empty
  level currently has Cube + TriggerBox and no lighting. The next owner action
  is making it visible, replacing TriggerBox with PlayerStart, and testing PIE.
- Active directive TD-001: stop only dependent paths at incomplete owner
  editor/PIE work; continue independent required preparation.

## Next Product Action

- Owner: add a floor and PlayerStart to `L_TamerLab`, run PIE for 10 seconds,
  and report `M0-2 완료` or the observed problem.
- Orchestrator after confirmation: guide lighting and NavMesh, then start M1
  Blackboard/Behavior Tree assets after the M0 gate.

## Verification Snapshot

- Read-only check: `Unreal/Unreal.uproject` exists.
- Read-only check: `Unreal/Source` does not exist; this is acceptable under
  D-0009.
- `Get-ChildItem Unreal -Recurse -Filter L_TamerLab.umap -File` exited 0 and
  found `Unreal/Content/Tamer/maps/L_TamerLab.umap` (13,372 bytes,
  2026-07-22 16:58:30 KST).
- M0 PIE evidence is pending owner confirmation.
