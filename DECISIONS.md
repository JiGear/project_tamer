# Decisions (append-only)

## D-0001 (TODO date) — Harness adoption

This project adopted the orchestration harness (see `.harness-version`).
`AGENTS.md` is the source of truth; the interactive loop is the default and
the orchestrated mode runs on explicit start instructions. Temporary
directives live in `DIRECTIVES.md` with confirmed lifetimes. Model floor:
no Claude subtask below Opus 4.8; final tier Fable 5; codex workers via the
plugin companion CLI with explicit model/effort. Local-only until a remote
is explicitly gated in.

> Note: D-0002…D-0007 are template-inherited references cited in `AGENTS.md`
> (from the cloned harness) and were not carried into this file; numbering
> resumes at D-0008 to match the AGENTS.md citation.

## D-0008 (2026-07-22) — Tamer cost model (overrides the model floor & D-0006)

Explicit user instruction. Plan economics: **Claude = economy plan → planning /
spec / orchestration ONLY, never authors product code; Codex = premium plan →
ALL product authoring (C++), design, review.** Therefore:

1. The Claude **Fable-5 final authoring tier is removed**. The dev escalation
   ladder ends at Codex `gpt-5.6-sol, xhigh`; on failure → stop + report with a
   dossier (both entries).
2. Architecture / plan passes run **in the main Claude session** — no Fable
   `architect` subagent spawn.
3. Milestone coordination **collapses into the main Claude session** for this
   mostly-linear solo DAG — no Opus `milestone-coordinator` subagents. Spawn one
   only for a genuinely parallel slice.
4. Codex writes C++ directly into `Tamer/Source/**` (`--cwd` = repo root,
   `--write`) on a single working branch; per-milestone worktrees only for a
   parallel slice.
5. **Product code = the Unreal project under `Tamer/`.** C++ (`Tamer/Source/**`)
   is Codex-authored; editor assets (`Tamer/Content/**`: BP/BT/BB/widgets/
   Niagara/input) are human-authored.
6. **Gate = UE compile-clean** (main session, out-of-sandbox; Codex sandbox
   can't build UE) **+ per-milestone `[사람·PIE]` human checklist** for
   editor/feel criteria. Both required for done.

Docs convention for this project: human-facing guides in `docs/plan/` are
written in **Korean** (per user); Codex-facing C++ orders stay in English.
Milestone specs live as drafts in `docs/plan/` (course-map + spec-M0-M1..M5).

## D-0009 (2026-07-22) — Blueprint/Behavior Tree learning direction

The owner selected all recommended options in the upfront planning QA:

1. Use a **Blueprint-first hybrid**: implement and learn systems in Blueprint
   first, adding C++ only when reuse, maintainability, or performance provides a
   concrete reason.
2. Author Behavior Tree Tasks, Services, and Decorators in Blueprint first;
   selectively migrate proven nodes to C++ later.
3. Start with the current UE 5.8 template character and build movement/AI before
   adding Paragon assets or GAS.
4. Track owner-authored BP/BT/BB/maps and Config; exclude generated data and
   large third-party asset packs from normal Git history (use LFS only after an
   explicit later decision).

This supersedes the C++-first sequencing assumptions in the draft `docs/plan/`
specs. Those files are reference material until rewritten; formal execution
authority lives in `docs/milestones/` and `ROADMAP.md`.

## D-0010 (2026-07-22) — Unreal project folder and project name

The owner replaced the Intro to Unreal template project with a new Blueprint
project at `Unreal/Unreal.uproject`. The filesystem project root and `.uproject`
name are therefore `Unreal`; the game/product concept remains Tamer, and
owner-authored assets continue under `/Game/Tamer/**`. This supersedes the
earlier `Tamer/Tamer.uproject` path assumption.

## D-0011 (2026-07-23) — Evidence-backed daily development journal

Permanent owner instruction. Maintain a project development journal so future
AI sessions can distinguish what happened on each workday, resume at the exact
milestone/flow boundary, and later reuse verified material in a portfolio.

1. `docs/devlog/README.md` is the journal index and format contract. Entries use
   `docs/devlog/day-<NN>-YYYY-MM-DD.md`, where `NN` increments on each KST
   calendar date when product development work is performed. Cross-midnight
   work records actual timestamps and may note that it belongs to one continuous
   work session.
2. At session start, read the latest entry and cross-check its cursor against
   `SESSION.md`, `ROADMAP.md`, the active milestone file, filesystem timestamps,
   and available editor/build/PIE logs. Evidence wins over stale summaries;
   correct every conflicting cursor before continuing.
3. At every session handoff and execution-cycle boundary, record: day/date,
   milestone and flow range, completed work, verification evidence, incomplete
   or residual work, the exact next flow, and portfolio candidates (problem,
   implementation, result, learning, and screenshots still needed).
4. Distinguish `authored`, `compile-clean`, and `owner PIE-verified`. Never mark
   a milestone or flow done merely because an asset exists or an AI remembers
   it; apply the milestone's actual gates.
5. Host PC, BIOS, driver, and blue-screen troubleshooting is excluded from this
   product journal and portfolio notes unless it directly changes product
   behavior/build and the owner explicitly asks to include it.
6. Portfolio candidates may be transformed into portfolio copy later, but they
   remain evidence notes until the owner reviews material intended for public
   use.

## D-0012 (2026-07-23) — Node-and-pin-level Unreal Editor guidance

Permanent owner instruction. Human-facing Unreal Editor guidance must be
actionable without guessing:

1. Begin every asset operation with its Unreal Content Browser path
   (`/Game/...`) and equivalent repository path.
2. For BP/BT/BB graph work, identify the exact source node and pin, instruct the
   owner to drag from that pin, give the literal search text, identify the exact
   result type to select, and name the destination pin. Include required
   Details-panel values.
3. When multiple results share a display name (for example `Move To`), identify
   the correct one by node owner/type/category, icon or context, and pin
   signature; mention the likely wrong alternatives.
4. Present only the next verification-sized chunk in Korean. Put an
   uninterrupted `작업 과정` first so the owner can follow it without reading
   explanations. Put rationale and the meaning of the created nodes afterward
   under `방금 만든 내용`; keep warnings/alternatives in a separate `주의점`.
   Default order: `경로 → 작업 과정 → 방금 만든 내용 → 주의점(필요 시) →
   완료 화면`. Review the owner's result or screenshot before giving the next
   dependent chunk.
5. Never claim unseen Blueprint wiring from an asset name, timestamp, or binary
   string. Keep authored, graph-inspected, compile-clean, and owner PIE-verified
   states separate.
6. Write explanations in Korean, but keep Unreal assets, editor menus, nodes,
   pins, search strings, and Details fields in the exact English displayed by
   the owner's editor. Do not translate labels the owner must search or match.
7. Before giving `World Outliner` or `Instance Editable` instructions, verify
   whether the Actor is level-placed or runtime-spawned. A GameMode
   `Default Pawn` or other spawned Actor receives references at runtime through
   spawn parameters, BeginPlay discovery, or its runtime owner; do not instruct
   the owner to edit an instance that does not exist before PIE.

## D-0013 (2026-07-23) — M3-4B supplemental verification waived once

The owner supplied screenshots of the `BPC_Command.IssueCommand` party loop and
Blackboard enum/object writes, judged it working, and instructed the session to
skip the remaining supplemental M3-4B verification and proceed directly to
M3-4C. This one-transition override is consumed immediately and does not waive
the M3 completion PIE gates or future verification by default.

## D-0014 (2026-07-23) — Commands automatically return to FreeHunt

Owner gameplay decision. `FreeHunt` is the persistent default state;
`Follow` and `AttackTarget` are one-shot overrides:

1. When Follow's Move To reaches the trainer successfully, set
   `CommandState = FreeHunt` and clear `CommandTarget`.
2. When an AttackTarget actor dies, becomes invalid, or is otherwise
   unavailable, set `CommandState = FreeHunt` and clear both `CommandTarget`
   and stale `TargetActor`.
3. Keep the R input as a manual cancel/reset to FreeHunt; automatic completion
   means the owner normally does not need to press it.
4. Automatic return must preserve immediate command response and must not
   duplicate party membership or restart the Behavior Tree.

## D-0015 (2026-07-25) — Defer enemy-Trainer king-capture mode until prototype completion

Owner gameplay/product decision. Do not expand the current M3–M5 prototype
scope with a mirrored enemy Trainer yet.

1. Finish the currently planned prototype and its playable-slice gates first.
2. After the prototype is complete, implement a small optional experimental
   mode in which each side has a Trainer/king and killing the opposing Trainer
   is the victory condition.
3. The first experiment should be minimal: an enemy Trainer as a Hostile
   objective, not a full mirrored player command system.
4. Playtest the mode and decide from observed fun/readability whether it should
   replace, coexist with, or be removed from the main loop.
5. Until that experiment begins, Hostile death remains the current
   non-revive `Destroy Actor` behavior and the active M3 cursor does not change.

2026-07-28 — TD-002 retired: the owner returned from travel, so the temporary
pause on Unreal Editor/Blueprint/PIE work expired and the normal M3 cursor was
restored.

2026-07-31 — TD-005 retired: the 2026-07-30 session-scoped provisional Enter
restart directive expired; M5 restart/replay returns to the recorded product
requirement and the temporary key/map binding may be replaced in a later
implementation cycle.

## D-0016 (2026-07-30) — Prefer supported Unreal Editor MCP authoring

Permanent owner workflow decision. When an enabled, project-approved Unreal
Editor MCP Toolset supports an editor asset operation, the AI should perform
that operation directly instead of transferring repetitive UI work to the
owner.

1. Use Epic's Unreal MCP server and its official editor Toolsets for supported
   operations such as UMG Widget Blueprint creation and widget-tree editing.
2. Never edit `.uasset` binary data directly. All asset mutation must occur
   through Unreal Editor APIs/Toolsets, with compile/save results inspected.
3. The owner performs only unsupported or judgment-heavy Editor interactions,
   following D-0012 guidance, plus the required PIE/game-feel verification.
4. Claude and Codex may connect independently to the same local Unreal MCP
   endpoint, but only one writer mutates an asset at a time. Codex cannot invoke
   Claude; handoffs use repository evidence and the shared harness.
5. If MCP is unavailable or a Toolset cannot express the required graph/UI
   change, fall back to the smallest next human verification-sized chunk
   instead of guessing or modifying binary assets outside the Editor.

## D-0017 (2026-07-31) — Demo data layer via Blueprint Structs + Data Assets

UE DataTables require a native C++ `FTableRowBase` row struct; Blueprint structs
cannot be DataTable row types. Under D-0009 (Blueprint-first, C++ only on a
concrete reason), the roguelike demo data layer is authored as **Blueprint Enums
+ Blueprint Structs + PrimaryDataAsset-based DBs** (no `Source/` module).

1. `docs/data/*.csv` are the authoring source of truth and are pre-formatted for
   a later native-DataTable import (headers match the planned row structs).
2. Demo populates only the `DemoIncluded=TRUE` / C-tier subset; full data later.
3. Post-prototype, when C++ is adopted, migrate structs to `FTableRowBase` and
   re-import the same CSVs unchanged (see `docs/orders/order-data-layer.md`
   Appendix). No CSV rewrite required.
4. This is the safe default recorded per CLAUDE.md; revisit if data-driven
   tooling/hot-reload needs justify the C++ struct module before the demo ships.

## D-0018 (2026-07-31) — Correct D-0017: Blueprint Structs are valid DataTable rows

D-0017 was based on an incorrect Unreal capability assumption. Unreal
DataTables can use a Blueprint User Defined Struct as their `Row Structure`;
the project's working `S_TamerWaveRow → DT_TamerWaves` path is direct local
evidence. D-0018 supersedes D-0017 where they conflict.

1. The demo data layer uses **Blueprint Enums + Blueprint Structs +
   DataTables**, with `docs/data/*.csv` remaining the authoring source of truth.
2. The CSV `Name` column is the canonical DataTable row key and is not
   duplicated as a `RowId` field.
3. Do not build parallel `PrimaryDataAsset` array databases solely to avoid
   DataTables, and do not introduce C++ merely to obtain `FTableRowBase`.
4. Native row structs remain an optional later migration only when a concrete
   C++ consumer, validation, tooling, or measured performance need justifies
   them under D-0009.

## D-0019 (2026-07-31) — Four-element prototype model; final boss is neutral

Owner gameplay/data decision. The prototype element model is intentionally
limited to `Grass`, `Water`, `Fire`, and `Neutral`.

1. `Neutral` means no element and receives the default ×1.0 matchup
   against every element.
2. The final boss `MON_20` uses `Neutral`; the unplanned `Mixed` and `All`
   concepts are removed from the active data model.
3. `MON_19` uses `Water` so it remains within the three-element triangle
   instead of introducing another neutral boss.
4. A hybrid or all-element system may be proposed later, but requires a new
   explicit gameplay decision and matching type-chart rules.

## D-0020 (2026-07-31) — Episode 1 Toto and the final boss are separate rows

Permanent gameplay/data identity decision resolving the demo boss mapping.

1. `MON_TOTO` is the Episode 1 Grass/Melee boss **뼈 수집가 토토** and reuses
   the current boss gameplay Blueprint for the demo.
2. `MON_20 혼돈의 왕` remains Mr.호프's Episode 4 Neutral/Control final form.
3. The two rows coexist; `MON_TOTO` never replaces or aliases `MON_20`.
4. Toto's authoritative skill references are `SK_Charge` and
   `SK_MaulSlash`; display labels belong to the referenced skill rows rather
   than the monster-row foreign-key fields.

## D-0021 (2026-08-01) — Party cost capacity grows from 3 to a hard cap of 9

Permanent gameplay/economy decision, inspired by the Teamfight Tactics
capacity curve.

1. A new run starts with an unlocked party cost capacity of **3**.
2. Meta currency upgrades increase that unlocked capacity progressively, with
   a permanent hard cap of **9**.
3. Deployment consumes the sum of each monster's `Cost`; if every deployed
   monster costs 1, the player may therefore field at most **9 monsters**.
4. Party UI and direct-selection input must support slots/indices `0–8` and
   keys `1–9`, while locked or unoccupied slots remain non-selectable.
5. Do not represent this progression by changing one `MaxPartySize` value to
   9. The R2 economy implementation must separate the hard cap (9) from the
   current unlocked capacity (default 3) and validate the summed monster cost.
6. The existing seven-slot M5 implementation is transitional and superseded
   as a target contract. Nine-slot support is not complete until HUD, input,
   registration/cost validation, and deferred PIE QA all pass.

## D-0022 (2026-08-02) — Direct party selection, lock-on commands, and five-row HUD paging

Permanent owner control/UI contract for the scalable 1–9 party model.

1. Number keys `1`–`9` select one occupied party slot. Selection is not merely
   a HUD highlight: later `AttackTarget` and `Follow` commands apply only to the
   selected member unless all-party selection is active.
2. A separate **select-all-party** action is required; it must not be inferred
   from an invalid/empty numeric slot.
3. Targeted combat uses the intended sequence **party selection → enemy
   lock-on → `AttackTarget`**. Lock-on is therefore a required command target
   source, not cosmetic camera-only feedback.
4. The party HUD displays at most five member rows at once. `Tab` pages the HUD
   between slots `1`–`5` and `6`–`9`; it does not cycle the selected party
   member.
5. The former `Tab` selected-index cycling implementation and its QA criterion
   are superseded. Existing direct-selection behavior remains transitional
   until command recipient filtering, select-all, lock-on, and nine-slot HUD
   paging are implemented and PIE-verified.
6. QA item 12 remains an owner-observation channel rather than a fixed scripted
   gate: the owner reports presentation/game-feel irritants when encountered.

Retirement (2026-08-02): TD-005 expired with the 2026-08-01 session; owner PIE
handoffs return to the D-0012 verification-sized default.

## D-0023 (2026-08-02) — Start is the first combat node of a run

Permanent run-map and data-schema decision.

1. Add `Start` to `E_NodeType` alongside `Battle`, `Elite`, `Event`, `Rest`,
   `Augment`, and `Boss`.
2. `Start` means the first combat node entered at the beginning of every run;
   it is not a safe lobby and may contain a `MonsterSet`.
3. `ZONE_01` (`풀숲 초입`) remains `NodeType=Start` and keeps its current
   Grass monster set.
4. The entry UI/base scene remains separate from the run-map node taxonomy.

## D-0024 (2026-08-02) — Balance-sensitive prices and magnitudes may use provisional data

Owner authorization for continued implementation while final balance is not
yet available.

1. Economy prices and numeric effect magnitudes may use explicit provisional
   values so data and gameplay work do not block on a later balance pass.
2. Provisional values live in source data, not scattered Blueprint literals,
   and must be labelled as temporary in the data reference.
3. The fixed demo starting weapon is `WPN_Dagger` with `UnlockCost=0`;
   `WPN_Slingshot` becomes a later unlock with provisional `UnlockCost=150`.
4. Relic magnitudes use the provisional `Value` column and the effect-specific
   units documented in `docs/data/BALANCE_TEMP.md`.
5. These values are tuning defaults, not final economy or combat promises;
   the formal balance pass may replace them without changing the system
   contract.

## D-0025 (2026-08-06) — Trainer animation scope uses local retargeted assets

Owner-approved A02 implementation decision.

1. Use the existing project Manny/Quinn animation inventory as the source and
   IK-retarget only the clips required by currently implemented `BP_Trainer`
   callsites to `SK_Trainer160_Visual_Skeleton`; no additional subscription or
   external animation pack is required for this prototype pass.
2. Q/E/R share one provisional command-issuing gesture. Their distinct command
   meaning remains in the existing `IssueCommand` enum/target calls, not in
   three separate animation assets.
3. LMB and RMB play distinct provisional visuals only when their existing
   cooldown-ready branch accepts the input. No gameplay impact notify or
   future skill-effect contract is inferred.
4. Current nonlethal damage and lethal Trainer defeat receive hit/death
   presentation because both already have live callsites. Jump and future
   combat/effect states remain out of scope.
5. The imported generic `NlaTrack` clips remain quarantined source previews:
   evidence shows a long dance/emote-like loop and a short airborne traversal
   fragment, not reliable idle/run/command/hit/death clips.

Retirement (2026-08-06): TD-006 expired at the end of the delegated
GPT/Claude/Hermes M5 documentation cycle; the temporary two-hour timebox no
longer applies.

## D-0026 (2026-08-06) — R1 initial run-loop and capture contract

Owner decisions for the first R1 vertical slice and its eventual capture target.

1. R1 capture is the combat-mark and post-clear candidate-selection design from
   `spec-r1-capture.md`; the older roadmap word `soothe` is narrative history,
   not a second active mechanic.
2. Episode 1 uses a playable three-depth branch followed by the Toto boss.
3. Before their later systems exist, Elite routes to a stronger zone encounter,
   Rest deterministically heals the party, Augment grants a deterministic no-op
   placeholder reward, Event is excluded from generation, and Boss routes to
   Toto as the terminal zone.
4. The generated graph is explicit state: `S_RunMapNode` records node identity,
   zone row, depth, type, element, outgoing IDs, and resolution; RunState keeps
   the map nodes and reachable node IDs. It is not regenerated implicitly on
   each map entry.
5. Across zone transitions, MonsterId, Level, XP, roster order, HP, and Down
   state persist. A captured monster joins the party immediately in the cleared
   zone and carries forward.
6. The final capture target offers up to three unique defeated-row candidates.
   Provisional tier chances are C/B/A/S/SS = 60/45/30/15/5 percent; a matching
   mark adds 40 percentage points capped at 95, Master is 100, an empty roll
   converts to Essence, over-capacity capture blocks pending an explicit swap,
   and Toto requires a high/master mark. TD-008 temporarily replaces this only
   for the first implementation cycle with one fixed candidate at 100 percent.

## D-0027 (2026-08-07) — C++ is the permanent fallback for brittle Blueprint automation

Permanent owner authorization for implementation and asset-pipeline work.

1. Blueprint remains appropriate for visual configuration, tuning, and proven
   gameplay callsites, but repeated manual graph construction is not a project
   requirement.
2. When Blueprint or AnimGraph automation is unavailable, brittle, or would
   require the owner to repeat mechanical editor work, Codex may introduce a
   reusable C++ module, class, or component and keep Blueprint as a thin
   configuration/call layer.
3. C++ adoption must preserve current gameplay behavior, Blueprint-owned data,
   and editor-authored assets; it does not authorize unrelated rewrites.
4. New native code must compile cleanly before its Blueprint integration is
   treated as usable, and the final runtime behavior still requires the normal
   owner PIE check.

2026-08-07 — TD-009 retired at the end of its parallelism trial cycle; conflict-free parallel dispatch completed without file collisions, and scheduling reverted to the recorded dependency-driven policy.

## D-0028 (2026-08-07) — Blueprint nodes must never overlap

Permanent owner rule for every Blueprint, AnimGraph, Behavior Tree, and other
node graph authored or modified in this project.

1. Never create or place a node on top of another node, and never leave node
   bounds overlapping at save or handoff time.
2. Node overlap is not allowed even as a temporary construction shortcut.
3. Preserve visible spacing and left-to-right execution flow. When a graph is
   too dense, split behavior into Functions or Collapsed Graphs, group it with
   Comment Boxes, and use Reroute Nodes for the remaining long connections.
4. A graph that compiles but violates this layout rule is not complete.

## D-0029 (2026-08-07) — Systemize repeated demo paths and ask only material decisions

Permanent owner workflow and architecture policy.

1. When a one-off demonstration path would be duplicated for multiple
   resources or planned content, replace it with a reusable data/configuration
   boundary rather than extending the special case.
2. The orchestrator proceeds autonomously on source-faithful internal design,
   implementation, validation, and documentation. It asks the owner only when
   a choice changes gameplay meaning, a public/data contract, ownership, the
   Definition of Done, or another material boundary.
3. Do not manufacture approval sections for implementation details that can be
   safely derived from evidence.
4. If a bounded evidence pass cannot resolve an ambiguity, ask immediately
   instead of spending a long cycle speculating or repeatedly polling.

2026-08-07 — TD-010 retired at the end of the animation recovery verification cycle; restored packages passed cache-disabled load/playability checks, and execution returned to the normal owner Editor/PIE handoff boundary.

## D-0030 (2026-08-07) — Batch human Editor/PIE QA permanently

Permanent owner workflow policy for Tamer development.

1. Do not stop automatic implementation, compile, static inspection, or
   evidence work at every human Editor-preview or PIE checkpoint.
2. Accumulate those human checks into a consolidated QA checklist and hand
   them to the owner in a later batch.
3. A deferred check remains open: never infer a pass, mark a milestone done,
   or advance a semantically dependent path as though the owner signed it off.
4. Independent implementation may continue while deferred QA accumulates.
   Required editor-authored schema/configuration is an authoring dependency,
   not QA, and still blocks only the path that consumes it.

## D-0031 (2026-08-07) — C05 canonical command schema is native

Owner-approved ownership change for the C05 canonical command contract.

1. `ETamerCommandType`, `ETamerRecipientScope`,
   `ETamerCommandTargetType`, `ETamerCommandArt`, and
   `FTamerCommandEvent` are native reflected types in `TamerRuntime`, not User
   Defined Enum/Struct assets under `/Game`.
2. The previously confirmed enumerators and seven canonical fields remain
   unchanged. `Issuer` and `CommandSequence` remain outside the canonical
   event, and C05 still emits an empty `ContextTags` container.
3. Blueprint remains the thin integration layer for the existing Q/E/R and
   Blackboard callsites. Native schema ownership does not replace
   `E_TamerCommand`, change existing public Blueprint signatures, or authorize
   a competing FreeHunt/Move event.
4. UHT/UBT and a reflection-based commandlet are the automatic schema gate;
   later consolidated Editor/PIE QA verifies Blueprint exposure and behavior.

## D-0032 (2026-08-07) — WindRush rules live in a native component

Owner-approved C05 Step 2 implementation boundary.

1. A reusable native Actor Component owns deterministic party-slot command-art
   initialization, WindRush eligibility, distance/cooldown state, and the
   calculated launch/feedback payload.
2. The component never polls input, ticks, launches the Character, applies
   damage, changes scale, or writes HUD text by itself.
3. Blueprint remains the thin effect adapter: it passes its existing Down
   state and canonical event, then uses a Triggered payload for
   `Launch Character`, the existing damage interface, Scale pulse, and HUD.
4. Provisional C05 balance values remain editable component defaults under
   D-0030/D-004; later consolidated PIE determines tuning, not source compile.

## D-0033 (2026-08-07) — The first ten-minute prototype is the arena slice

Owner requested an automatically completed prototype of roughly ten minutes.

1. The first duration target reuses the proven entry and arena path:
   `L_TamerEntry` → Main Menu → `L_TamerLab` → three waves/boss →
   Victory/Defeat → Enter restart. It does not pull the larger R1 run map,
   capture, economy, or progression systems forward.
2. C05 WindRush is part of this slice through the existing selected Attack
   command. Team Attack keeps its existing basic behavior and does not trigger
   WindRush.
3. TD-004 provisional wave tuning targets an 8–12 minute first clear with
   3/4/5 enemies across Waves 1/2/3 (Wave 3 includes the boss). Duration and
   difficulty remain a single later consolidated PIE tuning item under D-0030.
4. Automatic completion means native compile, schema smoke, Blueprint compile,
   deterministic graph wiring, and asset save. It does not infer the deferred
   human play-duration or game-feel result.

## D-0034 (2026-08-07) — Expand the arena slice into a route-and-event run

Owner explicitly expanded D-0033 after reviewing the arena-only baseline.
This decision supersedes D-0033 clauses 1 and 3 where they exclude R1 content,
and supersedes D-0026 clause 3 where it excludes Event nodes from the first
playable graph.

1. Keep the proven three-wave arena, but reinterpret it as the three combat
   beats of one short expedition: Grass start encounter → selected Fire/Water
   encounter → Toto boss. Route choices and non-combat nodes pause the wave
   transition rather than duplicating the combat loop.
2. The playable graph includes Shrine, Treasure, Rest, Augment, and Toto lore
   events. Event rewards and healing/augment magnitudes are provisional under
   TD-004; they are visible before selection and remain data/tuning work.
3. Per D-0027 and the owner's native-conversion instruction, reflected native
   row types and a GameInstance subsystem own runtime run state. The existing
   CSV files remain the authoring source; an idempotent editor commandlet
   imports all 30 monsters and five zones into native DataTables. Blueprint is
   only the one-call wave-clear bridge.
4. Spawned enemy Blueprint classes retain their existing melee/ranged/boss
   behavior and assets. A native identity layer assigns the selected zone's
   monster ID, element, function, movement speed, tags, and role scale so the
   same arena can exercise roster diversity without cloning graphs.
5. Automatic gates cover UHT/UBT, repeatable CSV import, deterministic route
   smoke, Blueprint compile/save, and whole-project Blueprint compilation.
   Human visibility, timing, feel, and input remain in the D-0030 consolidated
   PIE queue; capture remains a separate unfinished R1 slice.

## D-0035 (2026-08-07) — Every quality slice includes compatibility closure

Permanent owner workflow and product-quality rule.

1. Every quality-improvement slice identifies the contracts it may affect and
   closes compatibility within the same slice: existing save/runtime state,
   Blueprint callsites, native/reflected APIs, input methods, supported 16:9
   layouts, and data-driven content growth as applicable.
2. A quality change may not improve only the current demonstration while
   causing new resources, node IDs, party sizes, or later screens to overlap,
   silently default, lose input, or require duplicated special-case wiring.
3. Each slice records a compatibility matrix and runnable regression evidence.
   Human-only visual/feel checks remain explicitly open under D-0030 rather
   than being inferred from compile success.
4. Compatibility work does not freeze internal implementation. Internal
   refactors may proceed autonomously when public/data meaning and owner gates
   are unchanged; material contract changes still require an owner decision.

## D-0036 (2026-08-07) — Working animation output precedes AnimGraph systemization

Owner explicitly prioritized visible working animation over another animation
systemization pass after the assigned Anim Blueprint still produced no motion.

1. The A02 runtime may use an event-driven `AnimationSingleNode` fallback while
   the available Unreal graph-authoring API cannot persist AnimGraph nodes.
2. The fallback owns only presentation: it binds the engine's Character
   movement-update delegate for Idle/Move, binds movement-mode and landed
   delegates for Jump/fall/landing, consumes the existing explicit command/
   skill/hit/death calls, uses no component Tick or raw input/health/world
   scan, and never owns capsule movement or root motion.
3. Existing gameplay callsites remain authoritative. Q/E/R call Command only
   after `IssueCommand`; rejected cooldown inputs do not animate; nonlethal
   damage calls Hit; Defeat calls Death and retains the existing 1.5-second
   hide chain.
4. A future persistent AnimGraph may replace the fallback only after it proves
   the same visible behavior and compatibility gates. Until then, an empty
   AnimGraph or a merely assigned `AnimClass` is not an implementation pass.

## D-0037 (2026-08-08) — Presentation quality integration order

Owner fixed the next presentation-quality order and authorized temporary use
of the locally downloaded free assets.

1. Integrate footsteps and combat SFX first, Episode 1 environment second, and
   UI/VFX design as the third closure. Development may prepare disjoint slices
   in parallel, but integration and regression evidence follow that order.
2. Vendor packages remain immutable inputs. Project-owned profiles, components,
   derived assets, and UI adapters provide the product-facing contract.
3. Missing or unsuitable temporary assets must be reported and recommended
   after the pass rather than hidden behind unrelated placeholders. Temporary
   use does not waive provenance/license recording before distribution.
4. The Claude Design share is a visual reference, while
   `docs/design/UI-master-flow-v1.md` remains the accessible functional UI
   contract. Exact visual parity stays open until the share can be captured or
   the owner provides screenshots; implementation continues from the local
   functional contract and imported frame assets.

## D-0038 (2026-08-08) — Q01 unattended presentation seams

Q01 uses the following implementation defaults for the automatic prototype
closure. They preserve the ordered intent of D-0037 without requiring visible
Editor authoring.

1. Footsteps use no-Tick grounded horizontal-distance accumulation from the
   existing character movement delegate. AnimNotify footsteps are not added in
   parallel, preventing duplicate cues. One shared audio profile is assigned to
   exactly one `UTamerAudioComponent` SCS node on each of `BP_Trainer` and
   `BP_LearningAI` by an idempotent editor commandlet.
2. Episode 1 dressing remains a GAME/PIE `L_TamerLab` WorldSubsystem for this
   automatic slice. It subscribes at world BeginPlay and builds deterministic,
   collision-free Grass/Fire/Water/Boss perimeter presets without mutating the
   map. A later art pass may move the same preset data to a map-local actor.
3. `/Game/VRS_LowPolyNatureEssentials`, the LUT Variety folder, and
   `/Game/Tamer/Presentation` are explicit AlwaysCook roots. Other downloaded
   packs remain unadopted local inputs and are excluded from product Blueprint
   gates until selected.
4. The current route UI receives a shared style DataAsset and a procedural
   fallback. A full UMG route rewrite and exact Claude-share parity remain later
   visual work; the 9-node/11-edge route, focus, pause, cursor, and travel
   contracts are unchanged.

## D-0039 (2026-08-08) — Q01 ambient and bounded VFX adoption

1. `UTamerEnvironmentSubsystem` remains the only owner of theme ambience and
   ambient VFX. Each active theme has one non-spatial audio component; Grass
   additionally has one owner-scoped `NS_leaf` component. Theme replacement
   and world teardown stop/deactivate and destroy both before the dressing
   owner is removed.
2. The four downloaded vendor Wave assets have `bLooping=false` despite their
   names. Vendor files remain immutable. The project owns four looping
   `SC_Q01_*Ambient` cues, each with exactly one looping WavePlayer bound to one
   exact vendor Wave, and the audio profile references only those derived cues.
3. Raw `NS_Sparkling_Glow` and `NS_Sparkling_Star` remain unbound. Their finite
   completion and pause-safe destruction are not proven, so they cannot be used
   for accepted-route feedback. A later project-owned finite Niagara is
   required before route sparkle can be called complete.
4. The 54-file `FreeParticle_SoftTofu` pack is adopted as one bounded immutable
   dependency and explicit cook root. `Vefects` remains untracked and unused.

- TD-007 retired at its 2026-08-07 18:00 KST cycle-boundary check; the A02
  animation repair begun at 17:50 KST finished as its permitted in-flight unit,
  and the recorded M5 → R1 dependency order is restored for new work.

## D-0040 (2026-08-08) — Minimal verification-log retention

1. At each task-cycle boundary, remove run-created failed-attempt, duplicate,
   obsolete, and one-use allowlist logs as soon as their diagnosis is closed.
2. Preserve only the minimum current logs required for compile/audit/review
   evidence or an active root-cause investigation. Durable journal and
   milestone evidence records the relevant command, result, and conclusion.
3. Cleanup is local-only and exact-path scoped. Never remove owner-created
   logs, evidence required by an incomplete escalation, or unrelated temporary
   artifacts merely because they share a parent directory.

## D-0041 (2026-08-13) — Tripo candidates enter through a reproducible quarantine contract

1. Tripo Studio downloads and OpenAPI results first enter a hash-addressed,
   Git-ignored quarantine. They never become product assets merely because a
   generation or download succeeded.
2. A versioned manifest records prompt/input references, task or Studio
   reference, model version, timestamp, cost, license evidence, technical
   budget, intended asset type/name, and a `/Game/Tamer/**` destination.
3. Only candidates passing GLB structural/budget checks and the explicit
   license review gate receive byte-identical intermediate and Unreal import
   staging copies. Unreal Editor import and visual/PIE review remain human
   gates; this tooling never creates or modifies `.uasset` files.
4. The Tripo API adapter follows the official v3 endpoint split and refuses
   direct paid task creation without an explicit local `--approve-paid` flag.
   Tests use `TRIPO_API_BASE` with localhost mock endpoints only; secrets stay
   in `TRIPO_API_KEY` or the ignored local `.env`.
