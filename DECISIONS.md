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
