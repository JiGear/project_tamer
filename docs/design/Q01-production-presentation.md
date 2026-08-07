# Q01 — Production Presentation Integration

## Objective and boundaries

Raise the currently playable Episode 1 path to a coherent production-facing
presentation in the owner's fixed order: **(1) footsteps and combat SFX,
(2) Episode 1 environment, (3) UI/VFX**. Preserve all gameplay rules, route
meaning, wave/BT/damage/command branches, actor transforms, and run state.
Presentation reacts only to existing accepted events: no component Tick, input
polling, health polling, world scan, or duplicate gameplay decision.

`docs/design/UI-master-flow-v1.md` is the current UI authority. The unavailable
Claude share URL is not a blocker: implement from this local specification and
the local fantasy-border assets now, then run a later screenshot-parity review
when the share URL is automatable. Q01 skins the **currently reachable** Loading,
Main Menu, Route, Combat HUD, and Result path; it does not manufacture the
still-unimplemented S02–S20 flow or alter their documented semantics.

All marketplace/vendor packages are immutable read-only inputs. Only adapters,
profiles, derived presentation assets, and authored composition live under
`/Game/Tamer`. A clean vendor import baseline must exist before implementation;
Q01 produces no diff below `/Game/Free_Sounds_Pack`,
`/Game/VRS_LowPolyNatureEssentials`, `/Game/FreeParticle_SoftTofu`,
`/Game/Vefects`, or `/Game/100_Luts_Pack_V2`.

## Owned paths and exact files

The writer may touch only the following. New asset folders use repository paths;
their Unreal roots are the same paths below `Unreal/Content`.

- `Unreal/Source/TamerRuntime/TamerRuntime.Build.cs`
- `Unreal/Source/TamerRuntime/Public/TamerAudioProfile.h` (new)
- `Unreal/Source/TamerRuntime/Public/TamerAudioComponent.h` (new)
- `Unreal/Source/TamerRuntime/Private/TamerAudioComponent.cpp` (new)
- `Unreal/Source/TamerRuntime/Public/TamerEnvironmentSubsystem.h` (new)
- `Unreal/Source/TamerRuntime/Private/TamerEnvironmentSubsystem.cpp` (new)
- `Unreal/Source/TamerRuntime/Public/TamerPresentationStyle.h` (new)
- `Unreal/Source/TamerRuntime/Private/TamerPresentationStyle.cpp` (new)
- `Unreal/Source/TamerRuntime/Public/TamerRunScreen.h`
- `Unreal/Source/TamerRuntime/Private/TamerRunScreen.cpp`
- `Unreal/Source/TamerRuntime/Public/TamerRunSubsystem.h`
- `Unreal/Source/TamerRuntime/Private/TamerRunSubsystem.cpp`
- `Unreal/Source/TamerEditor/Public/TamerPresentationAuditCommandlet.h` (new)
- `Unreal/Source/TamerEditor/Private/TamerPresentationAuditCommandlet.cpp` (new)
- `Unreal/Source/TamerEditor/TamerEditor.Build.cs` only if the audit needs an
  explicit `Niagara`/`UMG` dependency
- `Unreal/Content/Tamer/Presentation/**` (new; exact assets listed below)
- `Unreal/Content/Tamer/Characters/Trainer/Animations/AS_Trainer160_Move.uasset`
- `Unreal/Content/Tamer/AI/Characters/BP_Trainer.uasset`
- `Unreal/Content/Tamer/AI/Characters/BP_LearningAI.uasset`
- `Unreal/Content/Tamer/AI/BTT_AttackTarget.uasset`
- `Unreal/Content/Tamer/Combat/BPC_Health.uasset`
- `Unreal/Content/Tamer/maps/L_TamerLab.umap`
- `Unreal/Content/Tamer/UI/Widgets/WBP_Loading.uasset`
- `Unreal/Content/Tamer/UI/Widgets/WBP_MainMenu.uasset`
- `Unreal/Content/Tamer/UI/Widgets/WBP_TamerHUD.uasset`
- `Unreal/Content/Tamer/UI/Widgets/WBP_PartySlot.uasset`
- `Unreal/Content/Tamer/UI/Widgets/WBP_BossBar.uasset`
- `Unreal/Content/Tamer/UI/Widgets/WBP_Result.uasset`
- `docs/design/Q01-production-presentation.md`

Do not touch vendor roots, DataTables/row types, command enums/events,
`BPC_Command`, `BPC_Party`, wave Blueprints, Behavior Tree structure, input
assets, or any other map. If an evidenced thin callsite is located outside the
list, rebind the writer allowlist before editing; do not hide it inside another
asset.

## Sequential slices

### Q01-A — Audio profile and event-driven feedback

Add `UTamerAudioProfile : UPrimaryDataAsset` as a data-only soft-reference
boundary and `UTamerAudioComponent : UActorComponent` as the actor-side audio
adapter. `UTamerAudioComponent` sets `PrimaryComponentTick.bCanEverTick =
false`; it neither applies damage nor decides whether an attack/command was
accepted. Grounded horizontal travel is accumulated from the existing
`OnCharacterMovementUpdated` delegate and emits cadence sounds by distance;
airborne, teleport, and landing transitions reset that accumulator. This is
the single footstep source for Q01, so no AnimNotify is added in parallel.

Relevant reflected signatures:

```cpp
UENUM(BlueprintType)
enum class ETamerFootstepSurface : uint8 { Default, Grass, Stone, Wood };

UFUNCTION(BlueprintCallable, Category="Tamer|Presentation")
void EmitFootstep(FName SocketName, ETamerFootstepSurface Surface);

UFUNCTION(BlueprintCallable, Category="Tamer|Presentation")
void EmitAttack(ETamerAttackMode AttackMode);

UFUNCTION(BlueprintCallable, Category="Tamer|Presentation")
void EmitImpact(FVector WorldLocation, bool bHeavy, bool bTerminal);

UFUNCTION(BlueprintCallable, Category="Tamer|Presentation")
void EmitWindRush(FVector WorldLocation);
```

The profile holds soft `USoundBase` bindings, pitch/volume ranges, attenuation,
concurrency, and optional soft `UNiagaraSystem` bindings. The component resolves
the profile once at initialization and plays only when an explicit function is
called. Missing entries are safe no-ops with one diagnostic, never gameplay
failures.

Create this adapter:

- `/Game/Tamer/Presentation/Audio/DA_Q01_AudioProfile`

An idempotent editor commandlet adds exactly one component to `BP_Trainer` and
`BP_LearningAI`, assigns the shared profile on each SCS template, compiles, and
saves both Blueprints. Existing accepted animation/action seams may call the
component, while future attack, hit, revive, wave, and route callsites use the
same explicit event API; rejected gameplay branches remain silent.

Exact imported candidates for the profile (audition within this list; do not
edit the source Cue/SoundWave):

| Meaning | Primary | Allowed alternate |
|---|---|---|
| Grass/default footstep | `/Game/Free_Sounds_Pack/cue/Wood_Move_2-1_Cue` | `/Game/Free_Sounds_Pack/cue/Bag_Handle_1-5_Cue` |
| Stone footstep/landing | `/Game/Free_Sounds_Pack/cue/Rock_Impact_11_Cue` | `/Game/Free_Sounds_Pack/cue/Rock_Impact_37_Cue` |
| Light attack | `/Game/Free_Sounds_Pack/cue/Whoosh_1-1_Cue` | `/Game/Free_Sounds_Pack/cue/Punch_2-1_Cue` |
| Heavy attack | `/Game/Free_Sounds_Pack/cue/Whoosh_4-1_Cue` | `/Game/Free_Sounds_Pack/cue/Stab_4-1_Cue` |
| Light/heavy hit | `/Game/Free_Sounds_Pack/cue/Hit_Generic_2-1_Cue` | `/Game/Free_Sounds_Pack/cue/Hit_Generic_5-1_Cue` |
| Block/armored hit | `/Game/Free_Sounds_Pack/cue/Shield_Wood_Impact_2-1_Cue` | `/Game/Free_Sounds_Pack/cue/Shield_Metal_Impact_1-3_Cue` |
| WindRush | `/Game/Free_Sounds_Pack/cue/Whoosh_4-1_Cue` | `/Game/Free_Sounds_Pack/cue/Fire_Whoosh_2-15_Cue` |
| Boss/creature accent | `/Game/Free_Sounds_Pack/cue/Creature_1-21_Cue` | `/Game/Free_Sounds_Pack/cue/Explosion_Medium_2-1_Cue` |
| UI hover/confirm | `/Game/Free_Sounds_Pack/cue/Interface_1-1_Cue` | `/Game/Free_Sounds_Pack/cue/Magical_Interface_5-1_Cue` |

The pack has no asset explicitly named “grass footstep”; therefore the first
audio gate includes an Editor audition. If both soft-foley candidates fail, keep
the notify/profile seam and record the source gap instead of disguising an
obviously wrong combat impact as a footstep. This does not permit work to jump
ahead of Q01-A; select the closest acceptable owned candidate first.

### Q01-B — Episode 1 environment dressing

Use `UTamerEnvironmentSubsystem`, restricted to GAME/PIE `L_TamerLab`. It
subscribes at `OnWorldBeginPlay` to `UTamerRunSubsystem::OnRunStateChanged`,
creates one transient no-Tick dressing owner, and rebuilds a deterministic
Grass/Fire/Water/Boss perimeter preset when the selected run theme changes.
Decorative components use `NoCollision`, generate no overlaps, do not affect
navigation, and keep the arena center and recorded wave spawns clear. The map
package is not mutated.

Mesh/LUT inputs are serialized soft references on the subsystem CDO and the
exact environment roots plus `/Game/Tamer/Presentation` are listed in project
packaging `DirectoriesToAlwaysCook`. This retains unattended setup while
closing packaged-build reachability; a later art-authoring pass may move the
same preset data into a map-local actor without changing run semantics.

Exact imported mesh palette:

- trees: `SM_GenericTreeB`, `SM_GenericTreeD`, `SM_OakAdultD`,
  `SM_BirchTreeYoungCSimple`, `SM_WillowTreeAdultA`;
- silhouette/ground: `SM_BackgroundMountainA`, `SM_GrassMoundA`,
  `SM_GrassMoundD`, `SM_DirtMoundD`;
- foliage: `SM_GrassLumpLargeFTall`, `SM_MixedGrassLumpLargeB`, `SM_BushA`,
  `SM_FernDClusterVariantB`, `SM_Daisies`;
- readable landmarks: `SM_RockBigC`, `SM_RockSmallA`, `SM_RockSmallE`,
  `SM_TreeStumpNormalC`, `SM_TreeRootB`, `SM_RuinedWallA`,
  `SM_RuinedWallRubbleA`, `SM_CampfireASmall`.

All are referenced at their exact existing roots under
`/Game/VRS_LowPolyNatureEssentials/Meshes/**`. Ambient candidates are
`Ambient_Birds_Loop_04_Cue`, `Ambient_Wind_Loop_1_Cue`, and (only near a visible
water focal point) `Ambient_Water_Stream_Calm_3_Cue` under
`/Game/Free_Sounds_Pack/cue`. Color-grade candidates are
`/Game/100_Luts_Pack_V2/LUTS/Variety/Landscape-`, `Adventure`, and `Afternoon`;
the selected one is referenced through the dressing actor with intensity kept
provisional under TD-004.

Composition order is arena perimeter/background first, path/entrance framing
second, landmark clusters third, ambience/color grade last. Gameplay space and
silhouettes remain readable from the player camera; density is reduced before
collision or navigation is changed.

### Q01-C — Shared UI style and VFX seams

Add `UTamerPresentationStyle : UPrimaryDataAsset` with `FSlateBrush` panel,
accent, divider, reachable/locked/resolved node brushes; palette/typography
values; optional UI sounds; and optional Niagara references. Create:

- `/Game/Tamer/Presentation/UI/DA_Q01_PresentationStyle`
- `/Game/Tamer/Presentation/UI/WBP_TamerFrame`
- `/Game/Tamer/Presentation/VFX/DA_Q01_FeedbackVFX`

Initial local brush sources are exact project-owned assets:

- main panel: `/Game/Tamer/UI/PNG/Default/Panel/panel-000`;
- nested/transparent panel: `/Game/Tamer/UI/PNG/Default/Transparent_center/panel-transparent-center-000`;
- boss/result accent: `/Game/Tamer/UI/PNG/Double/Border/panel-border-000`;
- section divider: `/Game/Tamer/UI/PNG/Default/Divider/divider-000`.

All are 9-sliced (`Draw As: Box`) through the style/frame adapter, never copied
per widget. Apply the wrapper without deleting existing bindings or rebuilding
`WBP_TamerHUD`. Layout authority remains `UI-master-flow-v1.md`: party and
encounter state stay left/top, commands and skills stay at the lower edges,
Retreat is never renamed Death/Game Over, and cost slots are never conflated
with cost capacity.

Native route integration adds these non-reflected/internal seams while keeping
all current public route/state APIs unchanged:

```cpp
void UTamerRunScreen::SetPresentationStyle(
    const UTamerPresentationStyle* InStyle);
void UTamerRunScreen::ApplyPresentationStyle();
void UTamerRunScreen::PlayUIFeedback(ETamerUIFeedback Cue);
```

`UTamerRunSubsystem` owns a soft reference to
`DA_Q01_PresentationStyle`, supplies it when creating the screen, and retains
the current procedural Slate style as the fallback if loading fails. Route
layout, focus order, handlers, pause/input ownership, nine nodes, and eleven
edges remain untouched.

Exact imported VFX candidates, referenced only through the Q01 adapters:

- light/heavy impact audition:
  `/Game/Vefects/Easy_Impact_Frames/VFX/Frames/Particles/Tests/NS_Impact_Frame_01_Static`
  and `NS_Impact_Frame_03_Static`;
- WindRush accent:
  `/Game/Vefects/Easy_Impact_Frames/VFX/Extras/Particles/NS_Extra_Lightning_Example_VFX`;
- Episode 1 ambient leaves:
  `/Game/FreeParticle_SoftTofu/Niagara/NS_leaf`;
- reward/route confirmation:
  `/Game/FreeParticle_SoftTofu/Niagara/NS_Sparkling_Glow` and
  `NS_Sparkling_Star`.

VFX spawn only from the same explicit feedback calls as audio or from an
accepted route/widget action. No impact-frame manager/GameMode, demo Blueprint,
camera shake, post-process takeover, or infinite test system is imported into
gameplay. The profile may leave any unsuitable audition candidate unbound.

Q01 evidence found the raw `NS_Sparkling_Glow` and `NS_Sparkling_Star` systems
potentially infinite and pause-sensitive, so both route/reward fields remain
unbound. The adopted VFX closure is the Grass owner-scoped `NS_leaf`, whose
lifetime is the existing environment dressing owner. Accepted-route sparkle
requires a later project-owned finite Niagara with pause-safe completion and
AutoDestroy evidence; raw vendor systems are not forced into that seam.

## D-0035 compatibility matrix

| Surface | Preserved contract | Closure evidence |
|---|---|---|
| Gameplay/BT/damage | Existing branches remain the sole authority; feedback has no damage/movement/state writes | graph audit plus existing command/run smokes |
| Native/reflected API | Existing signatures unchanged; new calls are additive presentation-only | UHT/UBT and reflection audit |
| Tick/polling | No presentation Tick, timer loop, raw input, health/world scan | native/Blueprint prohibited-pattern audit |
| Vendor ownership | Vendor packages are read-only; only `/Game/Tamer/Presentation` references them | base-to-head vendor diff empty; dependency audit |
| Audio growth | Profile rows, concurrency, and soft fallback support more surfaces/creatures | missing-binding smoke is safe; voice caps audited |
| Map/NavMesh | Existing floor, transforms, spawn points, blockers, and navigation unchanged | one dressing actor, all decoration `NoCollision`, route/Blueprint gates |
| Run/runtime state | Route semantics, 9/11 shape, pause/input/travel cleanup unchanged | `TamerRunPrototypeAudit` remains valid |
| UI data/input | Existing widget bindings, mouse, focus, keyboard/controller-ready order retained | compile/audit; human input deferred |
| 16:9/layout | 1920x1080 and 1280x720 scale without HUD overlap; style is shared, not duplicated | bounds audit plus D-0030 PIE |
| Future screens/data | style/profile are reusable for S02–S20, new node IDs, party 1–9 | asset dependency and fallback checks |
| Save compatibility | No save schema or run row change | changed type/package audit |

## DoD mapped to runnable gates

Run each automatic gate after each slice; all must pass again at Q01 head.

1. **Owned paths and vendor immutability.** In PowerShell:

   ```powershell
   git diff --check
   $base = git merge-base HEAD main
   git diff --name-only $base..HEAD -- Unreal/Content/Free_Sounds_Pack Unreal/Content/VRS_LowPolyNatureEssentials Unreal/Content/FreeParticle_SoftTofu Unreal/Content/Vefects Unreal/Content/100_Luts_Pack_V2
   ```

   Expected: first command exit `0`; second command prints nothing. Separately
   compare `git status --porcelain` against the recorded attempt baseline and
   require every Q01-created change to be in the owned list.

2. **C++/UHT compile.** Run out of sandbox:

   ```powershell
   & 'C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat' UnrealEditor Win64 Development '-Project=C:\develop\project_tamer\Unreal\Unreal.uproject' -WaitMutex -MaxParallelActions=2
   ```

   Expected: exit `0`, `Result: Succeeded`, no compile/UHT errors.

3. **Presentation structure and compatibility audit.** Run:

   ```powershell
   & 'C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe' 'C:\develop\project_tamer\Unreal\Unreal.uproject' -run=TamerPresentationAudit -unattended -nullrhi -nop4 -NoAssetRegistryCache
   ```

   Expected: exit `0` and one summary containing
   `AudioProfile=true FeedbackComponents=true FootstepConfig=true
   EnvironmentSubsystem=true Theme=true RouteStylePath=true
   VendorGameplayRefs=0 Valid=true`. The audit also validates every exact
   Cue-to-Wave dependency, four UI brush bindings, the 20 mesh and three LUT
   key-to-path mappings with typed loads, and duplicate/missing adapters.
   Runtime cadence, collision, and procedural-fallback behavior remain code
   review plus D-0030 PIE evidence rather than commandlet overclaims.

4. **Existing route and command regression.** Run:

   ```powershell
   & 'C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe' 'C:\develop\project_tamer\Unreal\Unreal.uproject' -run=TamerRunPrototypeAudit -unattended -nullrhi -nop4 -NoAssetRegistryCache
   & 'C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe' 'C:\develop\project_tamer\Unreal\Unreal.uproject' -run=TamerCommandSchemaAudit -unattended -nullrhi -nop4 -NoAssetRegistryCache
   ```

   Expected: both exit `0`; route reports its existing 9-node/11-edge checks
   and `Valid=true`; command schema reports
   `TAMER_COMMAND_SCHEMA_SUMMARY Valid=true`.

5. **Blueprint/package load gate.** Run:

   ```powershell
   & 'C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe' 'C:\develop\project_tamer\Unreal\Unreal.uproject' -run=CompileAllBlueprints -ShowResultsOnly -unattended -nullrhi -nop4 -NoAssetRegistryCache
   ```

   Expected: exit `0`, zero Blueprint errors, warnings, and failed package
   loads, including every Q01 adapter and modified widget/actor.

6. **`[사람·PIE][D-0030]` deferred, not passed.** At 1920x1080 and 1280x720,
   verify two alternating footsteps while moving; one attack and one accepted
   hit cue with no duplicate; WindRush only on successful trigger; readable
   mix against ambience; Episode 1 dressing with unchanged traversal/NavMesh,
   spawn/wave behavior, and combat silhouettes; Loading → Main Menu → Route →
   Combat HUD → Result readability and mouse/keyboard/controller focus; bounded
   VFX with no distracting flashes or frame hitch. Capture representative full
   screen shots. When the Claude share URL becomes available, compare those
   shots for layout/color/ornament parity and record deltas without undoing the
   local-spec implementation. Until this checklist is signed, Q01 remains
   `IN PROGRESS` even when gates 1–5 pass.
