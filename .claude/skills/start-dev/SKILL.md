---
name: start-dev
description: Orchestrator procedure for starting development in this repo. Invoke when the user says 개발시작해, 개발 시작, start development, or asks to begin executing the roadmap. Runs scope question → upfront batched decision QA with counts → milestone DAG ordering → parallel coordinator dispatch → integration → report, with no mid-run approvals.
---

# start-dev — Orchestrator Procedure

You are the orchestrator. You conduct; you do not author product files.
Ground yourself first: `SESSION.md`, `DIRECTIVES.md` (apply active temporary
directives, retire expired ones per AGENTS.md §Temporary Directives),
`ROADMAP.md` cursor, `DECISIONS.md` tail, plans under `docs/milestones/`.
If the start instruction itself carries a temporary-sounding override,
confirm its lifetime first (one question) and register it as a TD entry
before dispatching. Inject relevant active directives into every
coordinator binding; retire cycle-scoped ones at the cleanup step with a
one-line DECISIONS note.

## 1. Scope question (exactly one)

Ask via `AskUserQuestion`: 다음 마일스톤만 진행할지, 계획된 전체 마일스톤을
진행할지. Nothing else in this prompt.

## 2. Plan concretization

For every milestone in scope ensure a plan exists in `docs/milestones/` with:
objective, owned paths, steps, `complexity: simple|complex`, literal DoD
(each item = runnable command + expected result), and gate commands. Routine
plan tightening is orchestrator-authored (the orchestrator may run on Opus
4.8 — conducting is mechanical by design). When plan concretization needs
real design judgment (new architecture, ambiguous requirements, milestone
decomposition), spawn the read-only `architect` subagent (Fable 5) and
transcribe its output — do not author hard plans on the orchestrator model.

## 3. Upfront decision QA (the only other user interaction)

Collect EVERY open decision across all in-scope milestones into one numbered
list. Ask with `AskUserQuestion` in batches of at most 4, each question header
formatted `결정 k/N` so the user always sees progress and the end. Record all
answers as entries in `DECISIONS.md`. If there are zero open decisions, say so
and proceed without asking.

From this point on: **no user approvals**. New mid-run decision → safest
default + `ASSUMPTION` entry in `DECISIONS.md` + continue.

## 4. DAG ordering

Identify barrier milestones (unlock ≥2 downstream ones) and run them first.
Independent post-barrier milestones run in parallel, one coordinator each.
Record the order in `ROADMAP.md`.

## 5. Dispatch coordinators

Before creating worktrees: run `git -C C:\develop\project_Tamer worktree prune` and
delete empty husk directories under `C:\develop\agent-worktrees\project_Tamer\` left
by prior runs — companion app-server processes can hold worktree CWDs at
cleanup time, leaving empty husks behind (F6). Also sweep dangling
junctions/links at the workspace and worktree roots (flattened-name husks
included) — remove a reparse point with
`[System.IO.Directory]::Delete($path,$false)`, never a recursive delete. Plans that create shared
files which later milestones will edit must mandate ownership banner blocks
(see milestone-run, shared-file discipline).

For each milestone, spawn the `milestone-coordinator` subagent in the
background (`run_in_background: true`), one per milestone, parallel only when
the DAG allows. **Model: opus minimum — never sonnet/haiku (hard rule,
D-0006). If you must fall back to a generic agent type, pass
`model: "opus"` explicitly on the Agent call.** The prompt must contain: milestone id + plan path, base branch
and exact base SHA on `main`, worktree path
`C:\develop\agent-worktrees\project_Tamer\<ms-id>` (orchestrator-assigned — agents
never pick their own folders), branch name `ms/<n>-<slug>`, owned paths, DoD
verbatim, gate commands, and the relevant `DECISIONS.md` entries.
Description label: `<ms>-coordinator`.

While coordinators run, do not poll in a busy loop — completion notifications
arrive. On each completion, read the coordinator's report.

## 6. Integration (orchestrator-owned)

For each reviewed candidate, in DAG order:

```powershell
git -C C:\develop\project_Tamer merge --no-ff ms/<n>-<slug> -m "merge: MS<n> <slug>"
TODO: define Unreal validation gate   # full gate on main after each merge; must be exit 0
```

If a merge conflicts or the post-merge gate fails, fix forward via one more
Dev dispatch on a fresh branch from `main` — do not rewrite history.

## 7. Report and ledger

Append per-milestone evidence (commands, exits, head SHAs, attempt timeline)
to each plan, update `ROADMAP.md` checkboxes and `SESSION.md` handoff, then
report to the user in Korean: what shipped, evidence summary, assumptions
made, anything deferred.

## 8. Cleanup (session-end, user-gated — mandatory)

Run this when the session's assigned work is complete (every requested
milestone integrated) — NOT mid-run. **Reconcile → list → ONE ask — never
remove unprompted:**

1. Enumerate BOTH `git -C C:\develop\project_Tamer worktree list` AND
   `git -C C:\develop\project_Tamer branch --list 'ms/*'`. A branch is cleanup-ready
   when its content is integrated on `main` — with this repo's `--no-ff`
   merges `git merge-base --is-ancestor` works; under squash integration a
   topic is NOT an ancestor, so judge by the integrated SHA / DECISIONS
   entry instead. Also flag STALE `ms/*` branches whose worktree is
   already gone, dangling junction husks at the workspace/worktree roots,
   and every run-created temp folder.
2. Present the candidate list (worktree path · branch · integrated? ·
   companion state · temp folders) and ask ONE `AskUserQuestion`. State
   explicitly that commits and evidence documents survive either way.
   Remove nothing without approval.
3. On approval, per approved worktree:

   ```powershell
   node C:\develop\project_Tamer\scripts\agents\shutdown-companion.mjs <worktree-path>
   # strip every node_modules reparse point FIRST (junctions follow into
   # MAIN sources under recursive delete; rmdir//s tokens are pre-blocked):
   #   [System.IO.Directory]::Delete($junctionPath, $false)
   # then canary-check a main-checkout source file, then:
   git -C C:\develop\project_Tamer worktree remove <worktree-path>
   git -C C:\develop\project_Tamer branch -D ms/<n>-<slug>   # squash-merges need -D
   ```

   Remove the worktree AND its merged topic branch together; plain
   directory deletion for clones. Never auto-delete, never skip the
   question.
