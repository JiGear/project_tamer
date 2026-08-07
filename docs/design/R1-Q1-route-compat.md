# R1-Q1 — Route Map Quality and Compatibility Closure

## Objective

Replace the nine-node hard-coded presentation with a deterministic, data-driven
layout; add keyboard/controller-ready focus; and make the persistent
`UGameInstanceSubsystem` release/recreate its screen safely across phase changes,
world travel, and shutdown. Route/event meaning and all reflected contracts stay
unchanged. This slice implements D-0035 for the route screen; visual feel remains
open under D-0030.

## Owned paths

- `Unreal/Source/TamerRuntime/Public/TamerRunScreen.h`
- `Unreal/Source/TamerRuntime/Private/TamerRunScreen.cpp`
- `Unreal/Source/TamerRuntime/Public/TamerRunSubsystem.h`
- `Unreal/Source/TamerRuntime/Private/TamerRunSubsystem.cpp`
- `Unreal/Source/TamerEditor/Private/TamerRunPrototypeAuditCommandlet.cpp`
- `docs/design/R1-Q1-route-compat.md`

Do not edit `TamerRunTypes.h`, DataTables, Blueprint assets, animation assets,
or existing `UFUNCTION`/delegate signatures.

## Approach and signatures

1. Add a native-only testable layout seam in `TamerRunScreen.h`:
   `FTamerRouteLayout BuildTamerRouteLayout(const TArray<FTamerRunMapNode>&)`.
   Its result contains `CanvasSize` and centers keyed by `NodeId`; it is not a
   `USTRUCT` and adds no Blueprint/reflection contract.
2. Group by distinct `Depth`, sort depth ascending and each row by `NodeId`,
   then assign fixed X/Y pitches. Canvas size grows from maximum row count and
   distinct depth count, so arbitrary IDs, sparse depths, and added nodes cannot
   share a hit rectangle. Identical input always yields identical centers.
3. Lines and buttons consume the same layout result. Missing edge targets are
   ignored visually and failed by the audit; route rules still come only from
   `OutgoingNodeIds` and `UTamerRunSubsystem`.
4. Cache reachable `SButton` widgets in `Depth, NodeId` order. Disabled nodes
   are excluded from focus. After each rebuild, focus the current/reachable
   button through an active-timer callback; `Enter`, `Space`, gamepad Accept,
   Tab, and geometry-based directional navigation use the existing handlers.
   Event choices use the same first-enabled focus rule.
5. Add `virtual void Deinitialize() override`, private
   `DismissRunScreen(bool bRestoreOwnedInput)`, `HandleWorldCleanup(...)`, and
   `HandlePostLoadMap(UWorld*)`. Store/remove delegate handles, remove the old
   widget before travel, and recreate only in the new game world.
6. Track whether this screen introduced pause/input/cursor state. Never unpause
   a world that was already paused; restore the prior cursor and only restore
   game input owned by this screen. `Deinitialize` removes delegates/widget,
   clears `OnRunStateChanged`, transient catalogs/state, and calls `Super`.

## Compatibility matrix

| Surface | Preserved behavior | Regression closure |
|---|---|---|
| Reflected types/API | Existing structs, enums, delegates, UFUNCTIONs unchanged | UHT/UBT plus reflection route smoke |
| Existing route | Same 9 nodes, 11 edges, event/combat results | Existing route checks remain true |
| New IDs/depths | No name switch or fixed depth range | Synthetic sparse-depth/new-ID layout is stable and non-overlapping |
| Data growth | Canvas expands by row/depth cardinality | Every node has one center; every edge target resolves |
| Mouse | Reachable-only click remains | Locked buttons disabled; handlers unchanged |
| Keyboard/controller | Reachable/event focus and Accept work | Focus order deterministic; visual/feel deferred to PIE |
| 16:9 | Scale-to-fit remains at 1920x1080 and 1280x720 | bounds audit plus D-0030 visual check |
| Travel/shutdown | No stale widget/delegate/pause ownership | cleanup/recreate lifecycle audit and PIE travel |

## DoD and runnable gates

1. `git diff --check` -> exit `0`; changed paths are a subset of the owned list.
2. `& 'C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat' UnrealEditor Win64 Development '-Project=C:\develop\project_tamer\Unreal\Unreal.uproject' -WaitMutex -MaxParallelActions=2`
   -> exit `0`, `Result: Succeeded`.
3. `& 'C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe' 'C:\develop\project_tamer\Unreal\Unreal.uproject' -run=TamerRunPrototypeAudit -unattended -nullrhi -NoAssetRegistryCache`
   -> exit `0`; existing route checks plus `DynamicLayout=true`,
   `NoOverlap=true`, `NewIdsAndSparseDepths=true`, and `Valid=true`.
4. Run `CompileAllBlueprints -ShowResultsOnly -unattended -nullrhi -nop4
   -NoAssetRegistryCache` -> exit `0`, 0 errors/warnings/failed loads.
5. `[사람·PIE][D-0030]` at 1280x720 and 1920x1080: mouse and controller/keyboard
   select only reachable nodes; event focus starts enabled; travel/restart leaves
   one screen, correct pause/cursor state, readable spacing, and no runtime error.
