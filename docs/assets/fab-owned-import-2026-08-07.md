# Fab Owned Asset Import — 2026-08-07

## Scope

Download and organize only the already-owned Fab assets needed for the current
Ep1 Toto demo and the near-term Trainer animation pass. This pass does not wire
VFX, HUD, maps, Blueprints, materials, animation graphs, or gameplay.

## Import now

| Fab asset | Purpose | Planned project root |
|---|---|---|
| Low Poly Nature: Essentials | Ep1 grass-route environment kit | `/Game/Tamer/ThirdParty/Environment/LowPolyNature` |
| Advanced Village Pack | Setting/hub blockout and reusable village props | `/Game/Tamer/ThirdParty/Environment/AdvancedVillage` |
| Free Animations Pack | Candidate locomotion/command/skill animation source | `/Game/Tamer/ThirdParty/Animation/FreeAnimations` |
| Dynamic Falling & Rolling Animation Pack - Free Asset | Dodge, fall, landing, and recovery candidates | `/Game/Tamer/ThirdParty/Animation/DynamicFallingRolling` |

## Defer

| Category/assets | Reason |
|---|---|
| Basic RPG UI Starter Kit | HUD/UI design pass will select and integrate it later. |
| Immortal Loot Drop VFX, Fog Area, Eroding Circle Niagara System, Stylish Fire VFX, Free Niagara Particles, Easy Impact Frames | VFX and HUD will be planned together before import/integration. |
| Game Animation Sample | Large sample project; current prototype already has Manny/Quinn sources and does not need the full sample. |
| Soul: Cave, Dragon Cave, Inferno World, Atlantis Ruins | Later episode/boss themes, not required for the Ep1 demo. |
| Tibeuru template, Surface Forge, Dead Bodies, Stools, Lizzard | Duplicates current systems or has no current demo requirement. |

## Import rules

- Use only the user's existing Fab library; no purchase and no new license
  acceptance in this pass.
- Add each pack to `C:\develop\project_tamer\Unreal\Unreal.uproject`.
- Do not move `.uasset` files in File Explorer. Folder moves and redirector
  fix-up must happen through Unreal Editor asset tools.
- Prefer `/Game/Tamer/ThirdParty/**` for future normalized imports, but do not
  move already-imported vendor packages merely for naming. Q01 retains the
  immutable original roots and keeps all project-authored adapters under
  `/Game/Tamer/Presentation/**`.
- Do not edit vendor source assets in place. Derived materials, Blueprints,
  maps, retargeted animations, and UI widgets belong in project-authored
  feature folders.
- After every pack: save, fix redirectors, compile/load check, then record the
  original vendor folder and final destination below.

## Import ledger

| Fab asset | Downloaded | Added to project | Original vendor root | Final root | Load check |
|---|---:|---:|---|---|---:|
| Low Poly Nature: Essentials | yes | yes | `/Game/VRS_LowPolyNatureEssentials` | retained immutable at vendor root; consumed through Q01 environment subsystem | typed 20-mesh audit + UBT/Blueprint gate pass |
| Advanced Village Pack | pending | pending | pending | pending | pending |
| Free Animations Pack | yes | local-only, not adopted | `/Game/FreeAnimationsPack` | unchanged/untracked | excluded; unscoped diagnostic reports 29 vendor pose warnings |
| Dynamic Falling & Rolling Animation Pack - Free Asset | yes | local-only, not adopted | `/Game/DynamicFalling` | unchanged/untracked | excluded; root-motion roll set does not match Q01 scope |

## Q01 selected temporary assets — 2026-08-08

| Pack/root | Adopted subset | Product adapter | Automatic evidence | Provenance state |
|---|---|---|---|---|
| `/Game/Free_Sounds_Pack` | 9 Cue + matching Wave pairs | `/Game/Tamer/Presentation/Audio/DA_Q01_AudioProfile` | exact Cue path, Wave load, Cue-to-Wave dependency, two BP component assignments | listing URL/product ID/seller/license/acquisition proof still required before distribution |
| `/Game/VRS_LowPolyNatureEssentials` | full 76-file dependency-safe pack | `UTamerEnvironmentSubsystem` | exact 20 key/path/type loads; explicit AlwaysCook root | same provenance gate remains open |
| `/Game/100_Luts_Pack_V2/LUTS/Variety` | 62-file folder | `UTamerEnvironmentSubsystem` | exact Landscape/Adventure/Afternoon typed loads; explicit AlwaysCook root | same provenance gate remains open |
| `/Game/Tamer/UI/PNG` | 4 texture packages only | `/Game/Tamer/Presentation/UI/DA_Q01_PresentationStyle` | exact Box brush resource paths | source/provenance is unknown; distribution blocked |
| `/Game/FreeParticle_SoftTofu` | full 54-file pack, 10,901,304 bytes | Grass-only owner-scoped `NS_leaf` | typed exact CDO path/load, explicit AlwaysCook root, adopted-scope Blueprint gate | listing/license/acquisition proof still required |
| `/Game/Free_Sounds_Pack` ambient source | 4 Cue + 4 Wave packages, 36,547,609 bytes | four `/Game/Tamer/Presentation/Audio/SC_Q01_*Ambient` derived cues | exact one-WavePlayer graph, looping node, Cue-to-Wave dependency, byte-idempotent bootstrap | same provenance gate remains open |

No vendor source package was edited. Raw FreeParticle Glow/Star assets are
present only because the small pack is adopted as one immutable unit; they are
not referenced by the product. The remaining downloaded UI, Vefects,
animation, sound, template, and external-actor folders are local untracked
inputs, not Q01 product dependencies.

## Capacity guard

The C: drive had approximately 45.3 GB free before this pass. Stop before an
import if the launcher reports a combined download/install requirement that
would leave less than 15 GB free.
