# SPEC-R1-3 — Branching Map (StS)

Source of truth: Notion **"코어 시스템 상세"** §1, **"통합 설계"** §4-2.
Scope: an **Episode** = ~5 selectable stages (branching) → episode boss. Node
types Start/Battle/Rest/Augment/Boss. Art excluded (placeholder node icons). Schedule:
2주 aggressive. **Demo = Episode 1 (토토/Grass), 3~5 stages** (aim 5, min 3).
Full game = 4 episodes (Grass→Water→Fire→Neutral/호프).

## Context / reuse
`WBP_MapSelect` / `WBP_MapNode` (listed 🟡 in `order-M5-ui.md`). `RunSubsystem`
(SPEC-R1-2) for state. `E_NodeType` from the data layer (`order-data-layer.md`).

## Tasks
1. **Map generator (BP)** — build a small DAG for the episode: ~5 stage-depths +
   boss terminus, 2–3 branches per depth; deterministic by `RunState.RunSeed`;
   store node graph in `RunState`. (Demo Episode 1 may use 3 depths if time.)
2. **`WBP_MapSelect`** — render nodes as a `WBP_MapNode` column layout with
   connectors; only reachable next nodes are clickable; show a type icon
   (placeholder) **and an element icon on every node, always visible** (no
   scouting/reveal system — the map *is* the counter info). Zones are
   element-themed (§ spec-r1-zone), so the route inherently telegraphs its
   element. Pre-zone panel may hint "이 구역: <element> (권장 카운터: <element>)".
3. **Routing** — `Start` is the preselected first combat node (D-0023), then
   node select sets current node and routes: Start/Battle→zone combat
   (SPEC-R1-4); Rest→`WBP_Rest`; Augment→`WBP_Augment` (SPEC-R3-1); Boss→boss
   zone (SPEC-R3-3).
4. **Progress** — after a node resolves, return to map, advance the reachable
   set; the boss node ends the expedition.

## DoD (PIE)
A 3-depth branching map renders; the player picks a path; each node type routes
correctly; the boss node is reachable and ends the run.

## Notes
Art = placeholder icons; unreal-mcp UMGToolSet per D-0016; one writer per asset.
