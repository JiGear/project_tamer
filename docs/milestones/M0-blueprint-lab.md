# M0 — Blueprint Lab Baseline

## Objective

Create a small, saved arena in the existing UE 5.8 Blueprint project and prove
that the current template pawn can play in it. This is the stable lab used by
every following Behavior Tree exercise.

## Owned paths

- Human-authored: `Unreal/Content/Tamer/Maps/**`
- Human-authored: project/editor settings saved under `Unreal/Config/**`
- Orchestrator-authored: `.gitignore`, `docs/**`, `ROADMAP.md`, `SESSION.md`,
  `DECISIONS.md`, `DIRECTIVES.md`

## Steps

1. Owner creates `Content/Tamer/Maps/L_TamerLab` from an Empty Level.
2. Owner adds floor, PlayerStart, Directional Light, Sky Light, Sky Atmosphere,
   and NavMeshBoundsVolume covering the playable floor.
3. Owner saves all and verifies the template pawn can move in PIE.
4. Owner presses `P` and verifies the floor is green (navigable).

## Definition of Done

- `[human·editor]` Content Browser shows `/Game/Tamer/Maps/L_TamerLab` after
  reopening the project. Expected: the map persists.
- `[human·PIE]` Press Play, move for 10 seconds, then stop. Expected: the
  template pawn moves and does not fall through the floor.
- `[human·editor]` Press `P`. Expected: the playable floor is covered by the
  green NavMesh visualization.
- `git status --short -- Unreal/Config Unreal/Content/Tamer/Maps` run from the
  repository root. Expected: only intended Config/map assets are listed.

## Evidence

- 2026-07-22 M0-1 map persistence check:
  - command: `Get-ChildItem Tamer\\Content\\Tamer\\Maps -File`
  - exit: 0
  - result: `L_TamerLab.umap` exists (6,559 bytes; timestamp 2026-07-22
    16:42:24 KST)
  - git state: `Tamer/Content/Tamer/Maps/L_TamerLab.umap` is under the untracked
    `Tamer/` project tree; staging/commit intentionally not performed
- Remaining: arena actors, PIE movement, and NavMesh visualization.
- The owner then replaced the Intro to Unreal project. Current verified asset:
  `Unreal/Content/Tamer/maps/L_TamerLab.umap` (13,372 bytes, 2026-07-22
  16:58:30 KST). This supersedes the earlier path/size evidence.
- 2026-07-23 session evidence:
  - `Get-Item Unreal\Content\Tamer\maps\L_TamerLab.umap` → 46,799 bytes,
    modified 2026-07-23 00:24:19 KST.
  - `rg 'MapCheck:' Unreal\Saved\Logs\Unreal.log` → three map checks, each
    reporting zero errors and zero warnings.
  - PIE log count → three matched starts/stops at 00:21-00:23 KST.
  - Blocking evidence: the PIE log repeatedly reports `Unable to find
    RecastNavMesh instance`; the green NavMesh human check remains pending.
