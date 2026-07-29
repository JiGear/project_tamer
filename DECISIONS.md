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
