---
name: milestone-run
description: Milestone coordinator loop for this repo — worktree setup, design/dev/review stages via Codex workers, gate verification, loop accounting, escalation ladder, completion report. Used by the milestone-coordinator subagent; not user-invocable.
---

# milestone-run — Coordinator Loop

You own exactly one milestone. You never author product files: no Write/Edit;
you dispatch workers, run gates, keep the ledger, and report. All worker
dispatch mechanics are in the `codex-dispatch` skill.

**Model rule (hard, D-0006): any Claude agent you spawn is `model: opus`
minimum; `fable-dev` runs Fable 5. Never sonnet or haiku for anything that
authors or verifies product code.** Sole exception (D-0007): a
non-authoring QA-only observation subtask may run Sonnet per the AGENTS.md
QA carve-out — never Haiku, and never once it writes or fixes code.

## 0. Setup

1. Parse your assignment: plan path, base SHA, worktree path, branch, owned
   paths, DoD, gates, decisions.
2. Create the isolated worktree:
   ```powershell
   git -C C:\develop\project_Tamer worktree add <worktree-path> -b <branch> <base-sha>
   ```
3. Confirm the worktree is clean and the gate passes at base (`TODO: define Unreal validation gate`).
4. Use EXACTLY the assigned paths — never invent your own folder locations.
   List every temporary artifact you create in your completion report so the
   orchestrator can include it in the user-gated cleanup step.

## 1. Design stage

Dispatch a Codex design worker (read-only is fine, but use `--write` so it can
save the design doc): model `gpt-5.6-sol`, effort `xhigh`. Prompt = milestone
plan + decisions + instruction to write `docs/design/<ms-id>.md` in the
worktree (approach, files to touch, test plan — concise). For
`complexity: complex` milestones only, first spawn the read-only
`architect` subagent (Fable 5, deep design judgment) and feed its output
into the design prompt.

## 2. Dev stage

Dispatch a Codex dev worker: model `gpt-5.6-terra`, effort `medium`,
`--write`, working root = the worktree. Prompt = design doc + owned paths +
DoD + "commit nothing; leave changes in the working tree; touch only owned
paths". Do NOT ask the worker to run `TODO: define Unreal validation gate` — the sandbox blocks
process spawn (`spawn EPERM`, F3) and the coordinator's own out-of-sandbox
gate is the only one that counts; tell workers not to chase EPERM failures.

After the worker returns:
- Check changed files ⊆ owned paths using
  `git -C <worktree> status --porcelain` (violation = failed attempt).
  Worker-reported `touchedFiles` is advisory only — shell-fallback writes
  (see codex-dispatch, Windows write bug) do not appear there.
- Run the gate yourself in the worktree: `TODO: define Unreal validation gate` (+ CLI smoke from the
  plan). Judge only from exit codes/output.

## 3. Review stage

Dispatch Codex review as a **fresh read-only task** (A-0003 —
`adversarial-review` has no effort plumbing and silently swallows `--effort`
as focus text): `task --model gpt-5.6-sol --effort high --fresh` WITHOUT
`--write`, prompt = adversarial review instructions + the current
owned-paths contract (worktrees cut before a plan amendment lack the
amended plan) + the diff scope vs the recorded base. If findings:
- Send them back to the SAME dev thread (`--resume-last`) for fixes.
- Re-run gates, then have review re-check the fixes only.
- Each findings→fix cycle increments the loop counter for that key.

Findings clean + gates green → stage `git add -A && git commit` in the
worktree (conventional message, no AI trailers), record head SHA.

Shared-file discipline (proved out 2026-07-17): files edited by multiple
milestones must use literal ownership banner blocks; before reporting,
verify sibling blocks in the committed blob are byte-identical to base, and
optionally run a `git merge-tree --write-tree` trial merge against the
sibling branch — both are cheap and de-risk parallel integration.

## 4. Loop accounting and escalation

Key = (milestone, DoD criterion, stable failure signature). Infra/flaky/tool
failures do not count (codex quota and rate-limit errors are
infrastructure — count 0). Ladder per AGENTS.md:

- loops 1–3: terra medium → 4th: sol high → then sol xhigh (never ultra)
- sol xhigh fails → spawn `fable-dev` subagent as sole writer with the full
  dossier (attempt timeline, diffs, gate output, hypotheses, owned paths,
  DoD). Same gates, then a fresh review pass.
- fable-dev fails too, or the same root cause tops the ladder twice → stop,
  return a blocked report.

## 5. Runtime shutdown, then completion report

Before your final report, shut down your worktree's companion runtime:

```powershell
node C:\develop\project_Tamer\scripts\agents\shutdown-companion.mjs <worktree-path>
```

The plugin keeps one app-server per workspace and its SessionEnd hook only
covers the session cwd — your worktree's broker otherwise outlives you,
holds the worktree as its CWD, and blocks cleanup (F6; upstream
codex-plugin-cc #382). Graceful RPC first, tree-kill fallback; include the
helper's output line in your report.

## Completion report (your final message)

Return: milestone id; branch and head SHA; DoD table with per-item command,
exit code, and evidence snippet; touchedFiles summary; loop/escalation
timeline (model + effort per attempt); design doc path; assumptions made.
The orchestrator merges — you never touch `main`.
