# Q01 — Production Presentation Integration

## Objective

Apply the owner's locally downloaded temporary assets to the current playable
slice in three ordered closures: (1) footsteps and combat SFX, (2) Episode 1
environment dressing, and (3) production UI/VFX integration. Preserve every
existing gameplay and data contract; presentation observes successful events
and never becomes gameplay authority.

## Complexity

`complex` — the work crosses native runtime presentation, binary Blueprint
callsites, legacy vendor packages, route-state presentation, map readability,
and packaging/license evidence.

## Owned Paths

- `Unreal/Source/TamerRuntime/**/TamerAudio*`
- `Unreal/Source/TamerRuntime/**/TamerEnvironment*`
- `Unreal/Source/TamerRuntime/**/TamerPresentation*`
- `Unreal/Source/TamerRuntime/Private/TamerRunScreen.cpp`
- `Unreal/Source/TamerRuntime/Public/TamerRunScreen.h`
- narrowly required existing presentation adapters only
- `Unreal/Content/Tamer/Audio/**`
- `Unreal/Content/Tamer/Environment/**`
- selected project-owned UI/VFX adapters under `Unreal/Content/Tamer/**`
- selected vendor dependencies actually referenced by the adapters
- `docs/design/Q01-production-presentation.md`
- this plan, current session/devlog/asset ledger

Vendor source packages are read-only. Maps, run rules, wave counts, health,
commands, movement/capsule/root motion, and navigation contracts are not
presentation-owned.

## Ordered Slices

1. **Audio:** data-driven audio profile and no-Tick feedback component. Grounded
   horizontal distance drives temporary footsteps; existing accepted command,
   skill, damage, defeat, revive, wave, and route transitions drive one-shot
   sounds. Rejected inputs remain silent.
2. **Episode 1 environment:** L_TamerLab-only world subsystem creates transient,
   deterministic Grass/Fire/Water/Boss dressing from the current run node.
   Every mesh has collision and navigation influence disabled; spawn lanes and
   the central combat area remain clear. No map package is mutated.
3. **UI/VFX:** retain existing WBP public function contracts, improve the native
   route screen immediately with a shared production theme, then connect
   selected project adapters for leaf/sparkle/impact feedback. A future UMG
   route replacement must consume the same run subsystem instead of copying
   route rules.

## Compatibility Matrix

| Contract | Required closure |
|---|---|
| Gameplay | Presentation only observes successful existing events; no damage, cooldown, wave, route, capture, or command meaning changes |
| Movement | No Tick, root motion, capsule, launch, velocity write, or animation-state ownership |
| Map/navigation | L_TamerLab-only transient dressing; NoCollision and no nav influence; deterministic clearances |
| UI | Existing WBP_TamerHUD/MainMenu/Loading public functions and 1–9 party paging remain intact |
| Data growth | Profiles/presets own soft asset references; a missing temporary vendor asset degrades silently, never blocks play |
| Resolution/input | Existing 16:9 ScaleToFit, focus, cursor, and input-mode restoration remain valid |
| Vendor/package | Vendor assets are not edited; only selected dependencies are retained; UE5.8 load/cook and provenance remain explicit gates |
| Human evidence | Visual/audio taste and PIE remain open under D-0030 until the consolidated owner pass |

## Definition Of Done

1. `Build.bat UnrealEditor Win64 Development -Project=<repo>/Unreal/Unreal.uproject -WaitMutex -MaxParallelActions=2`
   → exit `0`, `Result: Succeeded`.
2. `UnrealEditor-Cmd.exe <uproject> -run=CompileAllBlueprints -ShowResultsOnly -unattended -nullrhi -nop4 -NoAssetRegistryCache`
   → exit `0`, 0 errors, 0 warnings, 0 failed loads.
3. Focused presentation audit commandlet/smoke loads every selected SoundCue,
   mesh, LUT, texture, and Niagara asset and validates exact adapter references
   → exit `0`, failed count `0`.
4. Audio smoke validates Tick disabled, grounded distance cadence, airborne
   suppression, landing, nullable refs, accepted-event one-shots, and no
   gameplay mutation → exit `0`.
5. Environment smoke validates exact L_TamerLab activation, Grass/Fire/Water/
   Boss preset mapping, deterministic transforms, collision/nav/tick disabled,
   and clearance from PlayerStart/wave spawns → exit `0`.
6. Existing run prototype audit remains unchanged and passes; `L_TamerLab.umap`
   hash and existing Blueprint public contracts are unchanged unless a reviewed
   thin presentation callsite is explicitly recorded.
7. `git diff --check` → exit `0`; changed files stay inside the recorded owned
   paths and unrelated downloaded packs remain unmodified/uncommitted.
8. `[사람·PIE]` deferred D-0030 checklist: audible but non-repetitive footsteps,
   readable combat sounds, unobstructed AI/spawns/telegraphs, visible zone theme
   switches, coherent route/HUD hierarchy at 1920×1080 and 1280×720, and no
   runtime/Blueprint errors.

## Asset Provenance Gate

The local packs are temporary owned-library inputs. Before distribution, record
each Fab listing URL/product ID, seller, license, and acquisition evidence.
The imported packs contain no license sidecars; UI PNG/SVG provenance is
currently unknown. This does not block local prototype evaluation, but it does
block a release claim.

## 2026-08-08 Automatic Evidence

Integrated candidate head: `9be80b0`.

- Audio foundation and review fixes: `c165302`, `0bc0de7`; final independent
  review `APPROVE - no findings`.
- Environment implementation, lifecycle/cook fixes: `9b8dd42`, `95bfc23`,
  `0861541`; final independent review `APPROVE - no findings`.
- Shared route style and lifetime fixes: `bf93251`, `bcc3edb`; final independent
  review `APPROVE - no findings`.
- Profile/style/BP bootstrap and audit: `de706d8`, evidence hardening through
  `c1facd4`, and byte-idempotence closure at `9be80b0`; final independent
  review `APPROVE - no findings`.

Root-orchestrator verification against `9be80b0`:

| Gate | Exit | Relevant output |
|---|---:|---|
| UnrealEditor UBT | 0 | `Result: Succeeded` |
| `TamerPresentationBootstrap` twice | 0 / 0 | all four `Changed=false`, `Saved=true`, `Valid=true`; four asset hashes unchanged |
| `TamerPresentationAudit` | 0 | `AudioProfile=true`, `FeedbackComponents=true`, `FootstepConfig=true`, `EnvironmentSubsystem=true`, `Theme=true`, `RouteStylePath=true`, `VendorGameplayRefs=0`, `Valid=true` |
| `TamerRunPrototypeAudit` | 0 | `TAMER_RUN_PROTOTYPE_SUMMARY Valid=true` |
| `TamerCommandSchemaAudit` | 0 | `TAMER_COMMAND_SCHEMA_SUMMARY Valid=true` |
| scoped `CompileAllBlueprints` | 0 | `0 errors and 0 warnings and 0 blueprints that failed to load` |
| `git diff --check` | 0 | no whitespace errors |

The Blueprint gate excludes only unadopted local import roots
`FreeAnimationsPack`, `DynamicFalling`, `Vefects`, `FreeParticle_SoftTofu`, and
the LUT demo map. An unscoped diagnostic compiled product Blueprints but also
reported 29 source-pose warnings inside the unadopted `FreeAnimationsPack`;
those warnings are not attributed to Q01 and that pack is not committed.

`[사람·PIE][D-0030]` remains open. Automatic gates do not prove audible mix,
visible environment composition, animation/audio timing, or Claude-design
visual parity.

## 2026-08-08 Ambient/VFX Follow-up Evidence

Candidate `fbcf2aa` added one non-spatial theme ambience and the owner-scoped
Grass `NS_leaf`; `dcdee55` replaced misleading vendor “Loop” cues with four
project-owned looping cues because all four vendor Waves actually reported
`bLooping=false`. Each derived cue has exactly one looping WavePlayer and one
exact vendor Wave. Vendor packages remain immutable.

Final independent review: `APPROVE - no findings`.

Root verification against `dcdee55`:

| Gate | Exit | Relevant output |
|---|---:|---|
| UnrealEditor UBT | 0 | `Result: Succeeded` |
| `TamerPresentationBootstrap` twice | 0 / 0 | all four ambient cues and profile `Changed=false`, `Valid=true` |
| five-asset SHA-256 check | 0 | profile and four derived cues byte-identical after both runs |
| `TamerPresentationAudit` | 0 | exact derived-cue graphs/Wave deps, leaf typed path/cook root, `Valid=true` |
| `TamerRunPrototypeAudit` | 0 | `Valid=true` |
| `TamerCommandSchemaAudit` | 0 | `Valid=true` |
| adopted-scope `CompileAllBlueprints` | 0 | FreeParticle included; 0 errors, 0 warnings, 0 failed loads |

The 54-file FreeParticle pack (10,901,304 bytes) and eight ambient source
packages (36,547,609 bytes) are adopted. Raw Glow/Star and the Vefects pack are
not referenced. Accepted-route sparkle remains open until a project-owned
finite, pause-safe Niagara system exists; the current automatic closure is
environment ambience plus ambient leaf VFX only.
