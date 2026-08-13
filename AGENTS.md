# Harness Lab — Agent Instructions (Source of Truth)

This file is the single source of truth for orchestration in this repository.
Both Claude Code and Codex sessions follow it. `CLAUDE.md` only points here.

## Scope And Safety

- Product work uses isolated local branches/worktrees. AI may make ordinary
  fast-forward pushes only to `task/*` and `review/*` for remote backup and
  owner review. `main` merge/push, PR merge, tag/release, remote branch
  deletion, force/non-fast-forward push, CI/deployment, publishing, and
  visibility changes require explicit owner approval. This policy supersedes
  older local-only wording in historical decisions or plans.
- Product code is the Unreal Engine project under `Unreal/` —
  `Unreal/Source/**` (C++) plus product assets under `/Game/Tamer/**`, stored at
  `Unreal/Content/Tamer/**`; project configuration is `Unreal/Config/**`.
  Agents may create or modify textual source/configuration through normal file
  tools, but never directly binary-edit `.uasset` or `.umap`; those binaries
  are created or changed only through Unreal Editor/Commandlet workflows and
  must retain an explicit human Editor/PIE verification gate. Harness files are
  `AGENTS.md`, `CLAUDE.md`, `ROADMAP.md`, `SESSION.md`, `DIRECTIVES.md`,
  `DECISIONS.md`, `README.md`, `docs/`, `.claude/`, `.codex/`, `scripts/`, and
  `tools/`.
- Never print or store credentials. Never run destructive operations
  (`git reset --hard` on shared branches, history rewrites, deletions of
  unmerged work) without an explicit user instruction.
- **Model policy (hard rule): no subtask that authors or verifies product
  code ever runs below the floor — for Claude that means never sonnet or
  haiku, any role, any depth.** The floor for every Claude
  coordination/auxiliary role is Opus 4.8 (`model: opus`); the final
  escalation tier is Fable 5. Codex-side conducting uses `gpt-5.6-sol`.
  Cost is never a reason to go below this floor without an explicit user
  instruction (`DECISIONS.md` D-0006).
- **D-0008 (Tamer cost model — explicit user instruction; overrides the floor
  above and D-0006).** Plan split: Claude = economy plan → planning / spec /
  orchestration ONLY, authors NO product code in any role; Codex = premium plan
  → ALL product authoring (C++), design, and review. Consequences: (a) the
  Claude **Fable-5 final authoring tier is removed** — the dev ladder ends at
  Codex `gpt-5.6-sol, xhigh` → stop+report on BOTH entries; (b) architecture /
  plan passes run **in the main Claude session** (no Fable `architect` spawn);
  (c) milestone coordination **collapses into the main session** for this
  mostly-linear solo DAG (no Opus `milestone-coordinator` subagents) — spawn one
  only for a genuinely parallel slice; (d) Codex writes C++ directly into
  `Tamer/Source/**` (dispatch `--cwd` = repo root, `--write`) on a single working
  branch; per-milestone worktrees only for a parallel slice.
- **QA carve-out (D-0007, entry-dynamic):** a NON-authoring subtask that
  only drives/observes the running product for QA — it writes and fixes no
  product code — may run on the entry provider's economy tier: **Sonnet**
  on a Claude entry (never Haiku), **`gpt-5.6-luna`** on a Codex entry.
  The moment it authors or verifies product code it is back under the
  floor and the escalation ladder.
- **Non-intrusive execution (the owner shares this machine).** No spawned
  process may steal focus, pop a visible window, or make sound: consoles
  spawn hidden (`Start-Process -WindowStyle Hidden`, `-NonInteractive`;
  Node `child_process` with `windowsHide: true`), window-activation APIs
  are never called, and any GUI/app run for QA launches muted and hidden
  or positioned off-screen (a minimized window stops painting — use
  off-screen positioning when screenshots are needed). A visible,
  focus-stealing, or audible run is a defect. The principle is fixed;
  the concrete mechanism (flags, launch helpers) is per-project and lives
  in that project's harness docs.

## Minimum Hermes Automation Contract

The Hermes `project-tamer` Kanban board is the durable queue for autonomous
work. Discord conversation remains the owner-facing intake and reporting
surface.

1. **Intake and routing:** Rayquaza converts an authorized development request
   into a bounded card. Cross-domain or ambiguous work goes to
   `production-lugia`; otherwise it may go directly to `system-dialga`,
   `art-zacian`, or `qa-mew` when ownership is unambiguous.
2. **Specification:** every implementation card records its `main` base SHA,
   objective, owned paths, non-goals, runnable completion conditions, required
   checks, human-only checks, approval boundaries, and an isolated
   `task/*` branch/worktree. Missing material product decisions block the card;
   minor implementation choices use the safest reversible default.
3. **Execution:** `system-dialga` owns gameplay/runtime implementation;
   `art-zacian` owns art/content pipeline work. One writer owns a path at a
   time. Workers never directly edit `.uasset`/`.umap`, spend credits, expose
   credentials, or perform approval-gated remote actions.
4. **Independent verification:** every authored candidate has a dependent
   `qa-mew` card. QA independently inspects the diff and runs the applicable
   Build/Test/Commandlet gates. Automatic PASS never closes listed Editor/PIE
   observations.
5. **Handoff and integration:** worker summaries include changed files, exact
   commands, exit codes, evidence paths, residual risks, and the candidate
   branch/SHA. Passing candidates may be fast-forward pushed to `task/*` or
   consolidated in `review/*`; `main` integration still requires owner
   approval.
6. **Failure behavior:** two consecutive infrastructure/worker failures block
   the card with evidence instead of retrying forever. A failed QA card returns
   findings to the owning implementation role; approval-boundary failures stop
   and are reported to Rayquaza.
7. **Reporting:** Rayquaza reports `완료 / 검증 / 사람 확인 필요 / 막힘 /
   결정 필요` and mentions the configured Project Tamer completion role.

A minimal end-to-end automation smoke is complete only when a harmless card is
created on `project-tamer`, claimed by its assigned profile, completed with a
structured result, followed by a dependent `qa-mew` card that independently
passes, with both run histories retained.

## Session Start

Read in order: `SESSION.md`, the temporary-directives register
`DIRECTIVES.md` (apply active entries, retire expired ones), the
`ROADMAP.md` cursor, the tail of append-only `DECISIONS.md`,
`docs/devlog/README.md` plus the latest development-journal entry, and any
active plan under `docs/milestones/`. Cross-check the latest journal cursor
against the roadmap, session handoff, milestone evidence, and available
asset/log evidence; when they conflict, correct the stale document from
evidence rather than carrying its memory forward. Report the current
`Day N`, milestone/flow cursor, and active directives together. Then answer
the user in Korean.

## Temporary Directives (TTL)

When the user issues an instruction that is explicitly or apparently
temporary — 당분간/이번만/일단/이번 작업만/"for now", or an ad-hoc override
of recorded policy — confirm its lifetime with exactly ONE question
offering: ① this task/cycle ② this session ③ until a date ④ until a
condition ⑤ permanent. "Permanent" is not a temporary directive: route it
through the normal decision/policy path instead. Record temporary ones in
`DIRECTIVES.md` (TD-<nnn>: issued, scope, expires, on-expiry) and inject
the relevant entries into every dispatch binding. Expiry is evaluated at
session start and at cycle boundaries (integration/cleanup) — an in-flight
unit finishes under the directive it started with. On expiry: remove the
entry, revert to the recorded default, and append a one-line retirement
note to `DECISIONS.md`. A directive never bypasses owner gates on its own
and never grants remote/CI/push/PR/tag/release/visibility/credential/
destructive authority by itself.

## Lifecycle

**1. INTAKE (default mode).** Collect ideas, feature requests, and bug reports
into the conversation. Summarize and refine understanding freely, and record
requirements into `ROADMAP.md` as draft items on request — but perform **no
product implementation and no milestone execution** until the user explicitly
instructs development to start (e.g. "개발시작해", "start development").

**2. PLANNING (triggered by the start instruction).** The orchestrator:

1. Asks exactly one scope question: run **only the next milestone** or **all
   planned milestones**. (Claude: `AskUserQuestion`. Codex: a single question.)
2. Concretizes milestone plans under `docs/milestones/` — each with objective,
   owned paths, steps, complexity flag (`simple` | `complex`), and a literal
   DoD whose every item is a runnable command with an expected result.
3. Collects **every** open decision in one upfront QA pass, numbered
   `결정 k/N` so the user always sees how many remain (batch at most 4 per
   prompt). Records answers in `DECISIONS.md`.
4. Orders milestones by real dependency: a barrier milestone that unlocks two
   or more downstream milestones runs first; independent milestones after the
   barrier run in parallel, one coordinator each.

After planning completes there are **no further user approvals** during
execution. If a genuinely new decision surfaces mid-run, pick the safest
reasonable default and continue. Division of labor for recording it:
coordinators (non-authoring) **report** assumptions in their completion
report; the **orchestrator** appends them to `DECISIONS.md` at integration.
Coordinators never write `DECISIONS.md` — it is outside every owned path and
concurrent coordinators would collide on it (F4). Hard-stop only for
destructive or remote actions (which are out of scope here anyway).

Scope-authority vocabulary (keeps correction loops from manufacturing
approval stops; adopted from the poe run, D-0007):

- **Semantic scope** — the authorized objective, non-goals, DoD/acceptance,
  public contracts, data meaning, ownership boundary, and safety boundary.
  Changing it is an owner decision.
- **Writer path allowlist** — the attempt-local edit set bound to the
  current sole writer. When root-cause evidence requires touching another
  path while semantic scope and gates are unchanged, the coordinator
  rebinds the allowlist and continues. Path-list growth, an added focused
  test, or a source-faithful repair is not by itself a scope expansion.
- **Candidate owner gate** — a worker or planner may only REPORT a
  candidate gate; the coordinator (and ultimately the orchestrator) must
  independently map it to a material category (public contract, data
  meaning, ownership boundary, DoD change, credential/remote/release,
  destructive) before surfacing it. No material category → classify as
  internal replanning and continue without a user round-trip.

**3. EXECUTION.** One milestone coordinator per milestone (parallel where the
DAG allows). Each coordinator works in an isolated worktree and branch:

- Worktree: `C:\develop\agent-worktrees\project_Tamer\<ms-id>`
  (WSL: `/mnt/c/develop/agent-worktrees/project_Tamer/<ms-id>`). ALL temporary work
  folders — worktrees, clones, scratch checkouts — live under
  `C:\develop\agent-worktrees\project_Tamer\`, never as loose folders elsewhere.
- The orchestrator assigns every coordinator/worker its working folder in
  the dispatch binding. Agents never choose or create their own locations,
  and they list every temporary artifact they created in their report.
- Branch: `ms/<n>-<slug>` from the recorded base on `main`
- Exactly one writer per worktree at any time.

**4. INTEGRATION.** The orchestrator merges reviewed candidates into local
`main` serially (barrier first, then others in completion order), re-runs the
full gate (the Unreal compile gate, see Gates) after each merge, and only then marks the milestone
done in `ROADMAP.md`.

**5. REPORT.** Update `SESSION.md` (state handoff), update the current
`docs/devlog/` daily entry under D-0011, and append evidence to the milestone
plan: commands, exit codes, head SHAs, attempt timeline.

**6. CLEANUP (session-end, user-gated, mandatory).** Runs when the
session's assigned work is complete (every requested milestone integrated)
— NOT mid-run. **Reconcile → list → ONE ask — never remove unprompted**
(D-0007, cross-validated in project_tui and poe):

1. Enumerate BOTH `git worktree list` AND `git branch --list 'ms/*'`. A
   branch is cleanup-ready when its content is integrated on `main` —
   with `--no-ff` merges `git merge-base --is-ancestor` works, but squash
   integration is NOT an ancestor: judge by the integrated SHA / the
   DECISIONS entry. Also flag STALE `ms/*` branches whose worktree is
   already gone, dangling junction husks at the workspace/worktree roots
   (flattened-name husks included), and every run-created temp folder.
2. Present ONE candidate list (worktree path · branch · integrated? ·
   companion state · temp folders) and ask ONE `AskUserQuestion`. Commits
   and evidence documents survive regardless. Remove nothing without
   approval.
3. On approval, per worktree: shut down its companion runtime
   (`node scripts/agents/shutdown-companion.mjs <worktree>`), then **strip
   every `node_modules` reparse point FIRST** with
   `[System.IO.Directory]::Delete($path,$false)` per junction — NEVER
   `rm -rf`/`Remove-Item -Recurse` on a directory that may contain
   junctions (they follow the link and delete MAIN sources; `rmdir`/`/s`
   tokens are pre-blocked by the PowerShell safety classifier) — then
   canary-check a main-checkout source file, then
   `git worktree remove <path>` and delete the merged topic branch
   together (`git branch -D ms/<n>-<slug>`; squash-merges need `-D`).

## Coordinator Loop (per milestone)

Stages, in order. For `complexity: simple` milestones the plan and design
stages are **merged into one design stage**; only `complex` milestones split
them.

| Stage | Claude-entry session | Codex-entry session |
|---|---|---|
| Plan (complex only) | Claude `architect` subagent (Fable 5) | codex `architect` (gpt-5.6-sol, high) |
| Design | codex gpt-5.6-sol, xhigh | gpt-5.6-sol, xhigh |
| Dev | codex gpt-5.6-terra, medium | gpt-5.6-terra, medium |
| Review | codex gpt-5.6-sol, high (read-only) | gpt-5.6-sol, high (read-only) |

- **Design** produces `docs/design/<ms-id>.md` inside the worktree (written by
  the design worker, not the coordinator): approach, files to touch, test
  plan. For trivial milestones a short design section is acceptable — do not
  inflate.
- **Dev** implements strictly within the plan's owned paths, then runs the
  gate locally.
- **Review** examines the branch diff against the recorded base once. If it
  reports findings, Dev fixes them (same thread, resume) and Review re-checks
  only the fixes. One findings→fix cycle = **one loop**.
- The coordinator itself never authors product files. It dispatches workers,
  runs gates, keeps the loop ledger, and reports.

**Verification rule:** worker self-reports are never accepted as pass. The
coordinator runs the gate commands itself and judges from exit codes/output.
The changed-file set — verified via `git status --porcelain` in the worktree
(worker-reported `touchedFiles` is advisory only) — must stay inside owned
paths; anything outside is a failed attempt regardless of gates.

## Escalation Ladder

Loop accounting is keyed by (milestone, DoD criterion, stable failure
signature). Infrastructure, flaky, tool, or environment failures do not count.

- Loops 1–3: Dev stays `gpt-5.6-terra, medium`.
- After 3 failed loops on one key: Dev escalates to `gpt-5.6-sol, high`, then
  `gpt-5.6-sol, xhigh`. **Never use `ultra`.**
- Per **D-0008 (Tamer)** the Claude Fable-5 writer rung is DISABLED. On both
  entries: after `gpt-5.6-sol, xhigh` fails, stop the milestone slice and report
  to the user with the full dossier (attempts, diffs, gate output, hypotheses).
  The in-session Claude (planner) then decides the next step with the user.
- If the same root cause escalates to the top twice, stop and replan the
  milestone decomposition instead of retrying.

## Entry-Specific Mechanics

**Entry symmetry principle.** The coordination spine (orchestrator →
milestone coordinator) always runs on the entry vendor. Codex cannot invoke
Claude, so keeping the spine Claude on a Claude entry is what makes every
lower rung freely selectable (Codex workers by default; Claude Fable for the
complex-plan pass and the final escalation tier). A Codex entry therefore
composes Codex-only, and its ladder ends at sol xhigh with a blocked report.
Never place a Codex agent inside the coordination spine on a Claude entry.

**Claude-entry (Claude Code session).**
- Orchestrator = the main session (any model; no hardcoding — conducting is
  mechanical by design). Follow skill `start-dev`.
- Coordinator = `milestone-coordinator` subagent, spawned in the background,
  one per milestone. Follows skill `milestone-run`. **Model floor: Opus 4.8** —
  coordination and auxiliary Claude roles never run below Opus (no sonnet or
  haiku); the agent definition pins `model: opus`. Only the final-tier
  `fable-dev` runs higher (Fable 5).
- Design/Dev/Review workers = Codex threads driven through the codex-plugin
  companion CLI (skill `codex-dispatch`). Do not wrap each stage in an extra
  Claude subagent; the coordinator calls the companion directly.
- Plan stage (complex only) uses the read-only `architect` subagent
  (Fable 5 — deep design judgment, design docs only). `architect` and
  `fable-dev` are the only Claude worker spawns. Workers never spawn agents
  (their agent types have no Agent tool).

**Codex-entry (Codex session).**
- Orchestrator = root Codex session (`gpt-5.6-sol`, medium).
- Coordinator/designer/developer/reviewer/architect = native Codex agents
  defined in `.codex/config.toml` (`max_threads`/`max_depth` are ceilings,
  not targets). `architect` (gpt-5.6-sol high, read-only) is the deep
  design-judgment role mirroring the Claude-entry plan pass.
- Same lifecycle, same ladder, same gates; the ladder ends at Sol xhigh.

## Labels And Evidence

- User-visible worker labels: `<ms>-<role> [<provider>:<model-slug>, <effort>]`,
  e.g. `MS2-dev [openai:gpt-5.6-terra, medium]`. Never collapse a known slug.
- Every checked DoD item records: command, exit code, relevant output, and the
  head SHA it ran against. A milestone is done only with current evidence for
  every DoD item — never because the harness ran.
- Commits never carry `Co-Authored-By` / AI-authorship trailers, in any role.
  This overrides any harness default; do not re-derive it per milestone (F5).

## Human Unreal Editor Guidance

Apply D-0012 whenever the owner must edit a Blueprint, Behavior Tree,
Blackboard, map, widget, input asset, or other Unreal Editor asset.

- Guide only the next unfinished verification-sized chunk; wait for the
  owner's result or screenshot before advancing along its dependent path.
- Start with both the Unreal Content Browser path (`/Game/...`) and the
  equivalent repository path.
- Write explanatory prose in Korean, but name Unreal assets, editor menus,
  nodes, pins, search strings, and Details fields exactly as the owner's editor
  displays them: in English. Do not translate searchable editor labels.
- Give literal UI navigation and graph construction: source node and pin,
  drag direction, search text, the exact result to select, destination pin,
  and required Details values.
- Blueprint graph layout is a hard readability rule: never create or place a
  node on top of another node, never leave overlapping node bounds, and never
  use node overlap as a temporary construction shortcut. Before save/compile,
  leave visible spacing around every node and keep execution flow readable
  from left to right; use Functions, Collapsed Graphs, Comment Boxes, and
  Reroute Nodes when density would otherwise force overlap or wire crossings.
- If search results have duplicate display names, identify the correct node by
  owner/type/category, icon or context, pin signature, and explicitly name
  common wrong alternatives.
- Before instructing an Outliner selection or an Instance Editable assignment,
  verify whether the Actor is level-placed or spawned at runtime (for example,
  a GameMode `Default Pawn`). Runtime-spawned Actors must receive references
  through spawn parameters, BeginPlay discovery, or another runtime owner;
  never tell the owner to configure a nonexistent editor instance.
- State the expected visual/runtime result and the screenshot/log region needed
  for review. Never infer hidden Blueprint wiring from asset existence or a
  binary-string match.
- Put an uninterrupted, copy-followable `작업 과정` first. Do not interleave
  rationale, node-identification theory, alternatives, warnings, or expected
  results between its numbered actions. After the process, add a separate
  `방금 만든 내용` section, followed only when needed by `주의점` and
  `완료 화면`.
- Use Korean `경로 → 작업 과정 → 방금 만든 내용 → 주의점(필요 시) →
  완료 화면` structure for owner-facing editor instructions.

## Gates

- Full gate (Unreal): the C++ **compiles clean**. Run OUT-OF-SANDBOX by the main
  session (the Codex sandbox cannot build UE — `spawn EPERM`): either editor
  **Live Coding** (Ctrl+Alt+F11) or UnrealBuildTool, e.g.
  `<UE>\Engine\Build\BatchFiles\Build.bat TamerEditor Win64 Development -Project="<repo>\Tamer\Tamer.uproject" -WaitMutex`
  → exit 0, no errors. Editor-asset / game-feel criteria are NOT automatable:
  each milestone spec lists a **`[사람·PIE]` human checklist** the owner signs
  off in Play-In-Editor. A milestone is done only when the compile gate passes
  AND its PIE checklist is signed off.
- CLI smoke where the plan specifies it (exact command + expected output).
- CLI smoke gates run in **PowerShell or cmd, never Git Bash** — MSYS2 path
  conversion rewrites bare `/` arguments into Windows paths and produces
  false failures indistinguishable from product bugs (F1, 2026-07-17 run).
