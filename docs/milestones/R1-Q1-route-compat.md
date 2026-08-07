# R1-Q1 — Route Presentation Compatibility Closure

## Objective

Make the native R1 route map safe for content growth and non-mouse navigation
without changing route meaning, reflected run data, or existing Blueprint API.

## Complexity

`complex` — layout, input focus, and GameInstance/world lifecycle interact.

## Owned paths

- `Unreal/Source/TamerRuntime/Public/TamerRunScreen.h`
- `Unreal/Source/TamerRuntime/Private/TamerRunScreen.cpp`
- `Unreal/Source/TamerRuntime/Public/TamerRunSubsystem.h`
- `Unreal/Source/TamerRuntime/Private/TamerRunSubsystem.cpp`
- `Unreal/Source/TamerEditor/Private/TamerRunPrototypeAuditCommandlet.cpp`
- `docs/design/R1-Q1-route-compat.md`
- this milestone, `SESSION.md`, `ROADMAP.md`, and current devlog evidence

`TamerRunTypes.h`, Blueprint/assets, DataTables, animation, and existing
reflected function/delegate signatures are excluded.

## Steps

1. Replace NodeId coordinate special cases with deterministic depth/ID layout.
2. Use one layout result for connector and node geometry.
3. Give the first reachable/event action deterministic focus while preserving
   reachable-only mouse activation and standard Slate navigation/accept.
4. Make screen teardown/recreation idempotent across subsystem shutdown/travel,
   restoring only pause/cursor/input state owned by the route screen.
5. Extend the route commandlet with production and synthetic compatibility
   assertions, then run full gates and one read-only review.

## Compatibility matrix

| Contract | Required result |
|---|---|
| Current graph | Existing 9 nodes/11 edges and all route/event results unchanged |
| Content growth | new IDs and sparse depths have deterministic unique hit rectangles |
| Blueprint/reflection | enum/struct/function/delegate names and signatures unchanged |
| Mouse/input | reachable click unchanged; enabled keyboard/controller-ready focus |
| Layout | 16:9 ScaleToFit retained; no fixed-ID fallback overlap |
| Lifecycle | no stale widget/delegate or foreign pause/input overwrite after travel |

## Definition of Done

1. `git diff --check` → exit `0`.
2. `Build.bat UnrealEditor Win64 Development -Project="C:\develop\project_tamer\Unreal\Unreal.uproject" -WaitMutex -MaxParallelActions=2`
   → exit `0`, `Result: Succeeded`.
3. `UnrealEditor-Cmd.exe C:\develop\project_tamer\Unreal\Unreal.uproject -run=TamerRunPrototypeAudit -unattended -nullrhi -NoAssetRegistryCache`
   → exit `0`; `DynamicLayout=true`, `NoOverlap=true`,
   `NewIdsAndSparseDepths=true`, existing route checks and `Valid=true`.
4. `UnrealEditor-Cmd.exe C:\develop\project_tamer\Unreal\Unreal.uproject -run=CompileAllBlueprints -ShowResultsOnly -unattended -nullrhi -nop4 -NoAssetRegistryCache`
   → 0 errors, 0 warnings, 0 failed loads.
5. Changed paths stay inside the allowlist and read-only review has no open P1.
6. `[사람·PIE][D-0030]` at 1280x720 and 1920x1080: readable non-overlap,
   reachable-only mouse/keyboard selection, enabled event focus, and correct
   pause/cursor/input after map↔combat/event travel. This remains open until
   the consolidated QA pass.

## Evidence — 2026-08-07

Candidate: `4f3cefe71908713042847eb607b06e985dfa9c95`.

- UBT command from DoD 2: exit `0`, `Result: Succeeded`; log
  `C:\Users\user\AppData\Local\Temp\tamer-evidence-4f3cefe\ubt.log`.
- Route commandlet from DoD 3: exit `0`; `DynamicLayout=true`,
  `NoOverlap=true`, `NewIdsAndSparseDepths=true`, and final `Valid=true`; log
  `C:\Users\user\AppData\Local\Temp\tamer-evidence-4f3cefe\route.log`.
- Whole-project Blueprint commandlet from DoD 4: `0 errors`, `0 warnings`,
  `0 blueprints that failed to load`; log
  `C:\Users\user\AppData\Local\Temp\tamer-evidence-4f3cefe\compile-all-blueprints.log`.
- Read-only review found five ownership/bounds issues. The developer fixed
  actual pause acquisition, foreign input-mode non-interference, exact-world
  travel filtering, exactly-once initial refresh, and exact hit-rectangle
  bounds. Fix re-review result: `APPROVE - no findings`.
- Automatic DoD 1–5 pass. Human DoD 6 stays open under D-0030, so R1-Q1 is
  compile/evidence complete but not human-PIE complete.
