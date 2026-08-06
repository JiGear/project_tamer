# A01 — Trainer 160 cm Rigged Visual Import

## Objective

Prepare `Trainer.160.glb` as a 160 cm rigged Unreal asset, import its two
embedded animation clips for later inspection, and assign only the new visual
mesh to `BP_Trainer`. Animation hookup and Manny/Quinn retargeting are deferred
to the next cycle.

## Complexity

`simple` — design and plan are one stage. The source has one armature and two
actions; no runtime animation graph is changed in this milestone.

## Source Facts And Safe Defaults

- Source: `C:\develop\project_tamer_assets\Tripo_Raw\Trainer.160.glb`.
- Source armature: 41 bones.
- Source body: 62 skinned mesh parts, 6,987 vertices, 4,417 triangles.
- Embedded actions: `NlaTrack` frames 1–260 and `NlaTrack.001` frames 1–20.
- The body world height is about 1.005 m despite the source filename. Scale the
  complete rig hierarchy uniformly to 1.600 m without applying destructive
  per-bone transforms.
- Remove the unparented, unskinned `Icosphere`; preserve all 62 body parts,
  skin weights, materials, and source actions for the preview.
- Import the actions but do not bind them to `BP_Trainer` in this milestone.
- Do not modify the current Trainer Animation Blueprint or retarget assets.

## Owned Paths

- `scripts/assets/**`
- `docs/design/A01-trainer-160-visual-import.md`
- `docs/milestones/A01-trainer-160-visual-import.md`
- `C:\develop\project_tamer_assets\Blender\SK_Trainer160_source.blend`
- `C:\develop\project_tamer_assets\Exports\FBX\SK_Trainer160.fbx`
- `C:\develop\project_tamer_assets\Exports\FBX\SK_Trainer160_NlaTrack.fbx`
- `C:\develop\project_tamer_assets\Exports\FBX\SK_Trainer160_NlaTrack_001.fbx`
- `C:\develop\project_tamer_assets\Reports\SK_Trainer160.json`
- `C:\develop\project_tamer_assets\Textures\SK_Trainer160\**`
- `Unreal/Content/Tamer/Characters/Trainer/**`
- `Unreal/Content/Tamer/AI/Characters/BP_Trainer.uasset`

## Steps

1. Add a rig-preserving GLB-to-FBX converter and machine-readable validation.
2. Remove only the unskinned Icosphere, scale the root hierarchy to 1.600 m,
   preserve the armature, weights, materials, and both actions, then export a
   skeletal FBX and working `.blend`.
3. Import into `/Game/Tamer/Characters/Trainer` as a new Skeletal Mesh,
   Skeleton, materials/textures, and two Animation Sequences.
4. Assign the new Skeletal Mesh to the inherited `Mesh` component of
   `/Game/Tamer/AI/Characters/BP_Trainer`, without changing Anim Class.
5. Compile and save `BP_Trainer`, inspect import evidence, then hand the owner
   one PIE visual check. If the existing Anim Class is incompatible, clear it
   only for this preview and record that exact state for the retarget cycle.

## Definition Of Done

1. Command:
   `powershell -NoProfile -File scripts/assets/convert-tripo-rigged.ps1 -InputPath C:\develop\project_tamer_assets\Tripo_Raw\Trainer.160.glb -AssetName SK_Trainer160 -TargetHeight 1.6`
   Expected: exit `0`, `status: ok`, one 41-bone armature, two actions, no
   `Icosphere`, and verified body height `1.600 m` within `0.02 m`.
2. Command:
   `powershell -NoProfile -Command "@('Unreal/Content/Tamer/Characters/Trainer','Unreal/Content/Tamer/AI/Characters/BP_Trainer.uasset') | ForEach-Object { if (-not (Test-Path $_)) { exit 1 } }; exit 0"`
   Expected: exit `0` after import and save.
3. Command: Unreal MCP compile of
   `/Game/Tamer/AI/Characters/BP_Trainer` with warnings treated as errors.
   Expected: success, zero errors, zero warnings, followed by a successful save.
4. `[사람·PIE]` Start PIE in `L_TamerLab` and verify that the player-controlled
   Trainer displays the new 160 cm character, remains inside the capsule near
   ground level, accepts movement input, and does not show the old mannequin.
   Animation quality is explicitly not a pass criterion for A01.

## Non-Goals

- Manny/Quinn or source-animation retargeting.
- Naming the two generic source actions by motion content.
- Material-atlas or draw-call optimization of the 62 source parts.
- Attack, hit, death, or locomotion animation hookup.

## Evidence — 2026-08-06 KST

Tested HEAD: `1299f2369d4dd2a72eb44860c38d4d4ab7813602`.

1. Rigged conversion and round-trip:
   - Command: `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/assets/convert-tripo-rigged.ps1 -InputPath C:\develop\project_tamer_assets\Tripo_Raw\Trainer.160.glb -AssetName SK_Trainer160 -TargetHeight 1.6 -Force`
   - Exit: `0`; output includes `status: ok`.
   - Result: one armature, 41 bones, 62 skinned parts, 6,987 vertices,
     4,417 triangles, actions `NlaTrack` and `NlaTrack.001`, only `Icosphere`
     removed, processed height `1.600000124 m`, FBX round-trip height
     `1.599998888 m`.
   - Report SHA-256:
     `D73CC39CBA7AA81FF8DB29D57B6C39865434E27E6778252BDB572187E7FEAFD8`.
     Parsed report traversal found `190` absolute paths, `missing=0`,
     `staged=0`.
   - The host blocks unsigned local scripts under its default execution policy;
     `-ExecutionPolicy Bypass` was used for this single local process.
2. Promotion failure safety:
   - With private test variable `A01_PROMOTION_FAIL_AFTER=3`, the converter
     exited `1` as expected during promotion.
   - All `191` pre-existing output SHA-256 hashes were unchanged and
     `stage_leftovers=0`; after clearing the variable, a normal `-Force` run
     again exited `0` with `status: ok`.
3. Unreal persisted candidate:
   - `/Game/Tamer/Characters/Trainer/SK_Trainer160_Visual`: 41 bones,
     62 sections, full local height `159.244367 cm`.
   - Skeleton:
     `/Game/Tamer/Characters/Trainer/SK_Trainer160_Visual_Skeleton`.
   - Animations:
     `SK_Trainer160_Visual_Anim_Armature_NlaTrack` and
     `SK_Trainer160_Visual_Anim_Armature_NlaTrack_001`.
   - `186` persisted Texture2D assets and `62` persisted Materials. Read-only
     dependency scan checked all `62`; `bad_count=0`, and each Material has
     exactly its BaseColor, Normal, and RM texture. Material graphs use
     BaseColor RGB, Normal RGB, RM R to Metallic, and RM G to Roughness.
4. Blueprint state:
   - `/Game/Tamer/AI/Characters/BP_Trainer.Mesh` references
     `SK_Trainer160_Visual`.
   - The former `ABP_Unarmed` targets the incompatible mannequin Skeleton, so
     only `Anim Class` was cleared. `AnimationMode=AnimationBlueprint`, relative
     location `(0,0,-89)`, rotation `(0,270,0)`, and scale `(1,1,1)` remain.
   - MCP `compile_blueprint(..., warnings_as_errors=true)` returned without an
     error; targeted `save_assets` returned `true`.
5. Environment/full gate:
   - UnrealBuildTool exited `1` before product compilation because Windows SDK
     `10.0.19041.0` is not installed. This is environment evidence, not a
     Blueprint compile failure.
6. Owner-approved cleanup:
   - The owner explicitly approved deletion of the five wrong-unit first-import
     files. Unreal AssetTools deleted exactly those five with `returnValue=true`.
   - Independent checks found `wrong_uasset_remaining=0`; asset-registry
     `exists=false` for all five. The corrected four core `_Visual` assets,
     `62` Materials, `186` Texture2D assets, and the `BP_Trainer` corrected mesh
     reference remain. Read-only review returned `APPROVE - no findings`.
7. Owner PIE gate:
   - `[사람·PIE]` Passed on 2026-08-06: corrected character visible, scale and
     ground placement acceptable, and movement works. T-pose is expected because
     animation hookup is deferred.

## Owner PIE — 2026-08-06 KST

- Owner report: the corrected character renders, its size looks appropriate,
  and player movement works in `L_TamerLab`.
- Screenshot evidence shows the new character in the gameplay viewport near
  the ground with the existing HUD and combat simulation active.
- The character remains in T-pose while moving and has no run/command
  animation. This is expected for A01 because `Anim Class=None` was the
  recorded safe preview state after the mannequin Skeleton incompatibility;
  animation hookup was explicitly outside this milestone.
- Result: the A01 human visual/capsule/ground/movement gate passes. A01 is DONE.
