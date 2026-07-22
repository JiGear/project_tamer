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
  stays reliable.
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
- `BPC_Command` produced missing Blackboard `Key Name` compiler errors during
  intermediate compiles at 00:52-00:53 KST. Later compiles at 00:54, 00:55,
  and 00:57 emitted no further compiler-error lines, and the asset was finally
  saved at 00:59:10. A fresh editor compile and PIE command test remain needed.
- Active directive TD-001: stop only dependent paths at incomplete owner
  editor/PIE work; continue independent required preparation.

## Next Product Action

- M1 and M2 are owner-PIE-confirmed done. The active work is finishing the M3
  barrier. Remaining M3 owner items, each ending in a `[사람·PIE]` check:
  1. Defeat flow: create `WBP_Defeat` (no UI/Widget assets exist yet) and wire
     GameMode `EndRun(false)` on trainer HP 0.
  2. 8s revive: dead party monster disables, then revives near the trainer with
     placeholder VFX; expose `ReviveSeconds` for feel tuning.
  3. Command wiring: Q/E/R instant command input (attack / regroup / mark) with
     zero cast delay; confirm the party snaps to the marked/lock-on target.
  4. Enemy trainer-aggro: an enemy occasionally targets the trainer for tension.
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
