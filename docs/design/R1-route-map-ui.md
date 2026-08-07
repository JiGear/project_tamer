# R1 Route Map UI — temporary vertical branch map

## Goal

Replace the reachable-node button list with a full bottom-to-top expedition
map while preserving `UTamerRunSubsystem` as the only route authority. The
reference image informs hierarchy and readability only; visuals are native
procedural Slate shapes/text so no borrowed art enters the project.

## Layout

The logical canvas is `1000 x 660`. Nodes never overlap and connectors paint
below their hit targets.

| Depth | Node | Center |
|---:|---|---:|
| 1 | `R1_D1_START` | `(500,610)` |
| 2 | `R1_D2_FIRE` | `(300,470)` |
| 2 | `R1_D2_WATER` | `(700,470)` |
| 3 | `R1_D3_SHRINE` | `(120,320)` |
| 3 | `R1_D3_REST` | `(370,320)` |
| 3 | `R1_D3_TREASURE` | `(630,320)` |
| 3 | `R1_D3_AUGMENT` | `(880,320)` |
| 4 | `R1_D4_LORE` | `(500,175)` |
| 5 | `R1_D5_BOSS` | `(500,45)` |

The 11 edges come exclusively from each node's `OutgoingNodeIds`; UI code
does not reimplement route rules. `GetAllMapNodes()` returns stable
`Depth ASC, NodeId ASC` order so display never depends on `TMap` iteration.

## States and behavior

- locked: dark translucent tile and brown dotted edge, input disabled;
- reachable: parchment tile, element-colored icon, bright gold dotted edge;
- resolved: dark tile, gold check, gold completed edge;
- events retain the existing event-choice modal flow.

`SScaleBox(ScaleToFit)` preserves the layout at 1920x1080 and 1280x720. Node
hit areas are 124x90 on the logical canvas. Temporary icons are font/procedural
symbols and can later become node-type brushes without changing route data.

## Ownership and regression boundary

Implementation is confined to `TamerRunScreen`, `TamerRunSubsystem`, and the
route audit. It does not modify animation sequences, the Animation Blueprint,
monster data, event meaning, wave progression, or pause contracts. Trainer
animation wiring is repaired and verified as a separate A02 defect.

## Verification

- UBT `UnrealEditor Win64 Development`: exit 0, `Result: Succeeded`.
- `TamerRunPrototypeAudit`: exactly 9 nodes, 11 edges, stable ordering, all
  existing route/event flows remain true.
- `CompileAllBlueprints`: 0 errors, 0 warnings, 0 failed loads.
- `[사람·PIE]` deferred under D-0030: visual spacing, connector readability,
  reachable-only input, event overlay, and supported 16:9 resolutions.
