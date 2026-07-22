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
