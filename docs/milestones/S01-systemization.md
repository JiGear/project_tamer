# S01 — Runtime systemization and demo-code removal

## Objective

Remove A02's one-off automatic demonstration code and establish a reusable,
data-driven animation profile plus an explicit event-driven runtime boundary.

## Complexity

`complex`

## Owned paths

- `Unreal/Source/TamerRuntime/**`
- `Unreal/Source/TamerEditor/**`
- `Unreal/Source/UnrealEditor.Target.cs`
- `Unreal/Unreal.uproject` only if a module registration is required
- `docs/design/S01-systemization.md`
- `docs/milestones/S01-systemization.md`

All `.uasset` files, `BP_Trainer`, `ABP_Trainer160`, party/command/HUD assets,
maps, data schemas, and existing animation pipeline outputs are read-only.

## Steps

1. Add the reusable `UTamerAnimationProfile` resource contract.
2. Restore the driver to explicit calls and current-AnimInstance slot playback.
3. Restore the bootstrap to an explicit idempotent ensure helper.
4. Remove unused runtime dependencies introduced by input polling.
5. Run static forbidden-pattern and whitespace gates.
6. Move read-only, root-parameterized animation auditing into an editor-only
   module so shipping runtime code has no editor dependency.
7. Run the hidden UnrealEditor Win64 Development compile gate once the owner is
   not actively using the Editor executable.
8. Stop before Data Asset creation, Blueprint configuration, preview, or PIE.

## Definition of Done

1. PowerShell:
   `rg -n "WasInputKeyJustPressed|TActorIterator|UTickableWorldSubsystem|FindFProperty|GetActorEnableCollision|PlayAnimation|TickComponent" Unreal/Source/TamerRuntime`
   → exit `1`, zero matches.
2. PowerShell:
   `rg -n "PlaySlotAnimationAsDynamicMontage|PlayCommand|PlaySkill1|PlaySkill2|PlayHit|PlayDeath|EnsureAnimationDriver|UTamerAnimationProfile" Unreal/Source/TamerRuntime`
   → exit `0`, all public boundary names present.
3. PowerShell: `git diff --check -- Unreal/Source/TamerRuntime docs/design/S01-systemization.md docs/milestones/S01-systemization.md`
   → exit `0`.
4. Hidden UBT:
   `Build.bat UnrealEditor Win64 Development -Project="C:\develop\project_tamer\Unreal\Unreal.uproject" -WaitMutex`
   → exit `0`, `Result: Succeeded`, no compile/link error.
5. Changed-path check: no `.uasset`, map, party, command, HUD, data schema, or
   input asset changed by S01.
6. `[사람·Editor]` create/configure one Trainer animation profile and verify
   the native profile/driver nodes load; this is a later D-0012 chunk.
7. `[사람·PIE]` locomotion, jump, command, both skills, hit, and terminal death
   behave correctly with no runtime error; this remains open until #6 passes.

## Stop boundary

S01 source work stops after compile-clean. It does not author or rearrange
Blueprint nodes and does not claim product completion before the owner gates.

## Evidence — 2026-08-07

- Base HEAD: `931f97d444a09608ee975aa51b69f9ccc6b66068` (working tree was already dirty).
- Forbidden-pattern scan in `TamerRuntime`: exit `1`, zero matches.
- `git diff --check`: exit `0`; only existing line-ending notices.
- UBT attempt 1: exit `1`; `TamerAnimationProfile.h` used the wrong UE 5.8
  include path `Engine/PrimaryDataAsset.h`.
- UBT attempt 2, after changing it to `Engine/DataAsset.h`: exit `0`,
  `Result: Succeeded`; both `UnrealEditor-TamerRuntime.dll` and
  `UnrealEditor-TamerEditor.dll` linked successfully.
- Read-only commandlet smoke:
  `UnrealEditor-Cmd.exe ... -run=TamerAnimationAudit -Root=/Game/Tamer/Characters/Trainer/Animations ...`
  → exit `0`, `Audited=8 Failed=0`, zero commandlet errors.
- Supplemental `Unreal Win64 Development` run compiled every TamerRuntime
  translation unit, then failed in the installed-engine final link with
  unresolved engine globals such as `GInternalProjectName`; this is recorded
  as target/project-name infrastructure debt and is not the UnrealEditor gate.
- DoD 1–5 pass. DoD 6–7 remain open at the owner Editor/PIE boundary.

## Recovery evidence — 2026-08-07

- The systemization commit unintentionally captured already-dirty animation
  packages alongside source work. The owner reported that their Content
  Browser previews regressed.
- Restored `ABP_Trainer160` plus Command, Death, Hit, Idle, Move, Skill1, and
  Skill2 packages byte-for-byte from `931f97d` (`Trainer Animation`). The new
  Jump package, `BP_Trainer`, and systemization source were preserved.
- All eight restored package hashes exactly match `931f97d`. Idle returned
  from 387,927 bytes to its known-good 563,031-byte package.
- Extended the read-only audit to require a valid Skeleton, nonzero tracks,
  frames, and duration. Hidden UBT exited `0`, `Result: Succeeded`.
- Cache-disabled smoke (`-NoAssetRegistryCache`) exited `0`: all eight assets
  use `SK_Trainer160_Visual_Skeleton`, each has 41 tracks, durations range from
  0.700 to 7.567 seconds, and the summary is `Audited=8 Failed=0`.
- No headless run wrote Asset Registry cache or saved a product package.
- Owner visual Editor/PIE confirmation remains open.
