# MS<n> — <Title> (harness v2 plan template)

Copy for NEW milestone plans. Do not retrofit accepted plans with recorded
digests. Sections marked (binding) become the coordinator's execution
binding at dispatch; keep them literal.

- complexity: simple | complex   (complex ⇒ separate Fable/Sol-xhigh plan
  pass before design)
- child repository (binding): poe-utils | databank-poe1-data |
  databank-poe2-data | pob-unofficial-wrapper
- worktree (binding): /mnt/d/agent-worktrees/poe-unofficial-databank/<repo>/<task>
  (Windows: D:\agent-worktrees\poe-unofficial-databank\<repo>\<task>;
  state whether it must be created or an existing recorded worktree adopted)
- branch / exact base (binding): work/<task> @ <sha>
- sole writer (binding): one role at a time; record handoffs
- authority source (binding): direct instruction | standing roadmap
  authority (cite the DECISIONS entry)

## Objective

One paragraph. Non-goals explicitly.

## Owned paths (binding)

Exhaustive list. Shared files edited by multiple milestones must use
ownership banner blocks, with each milestone owning only its block.

## Steps

Numbered, minimal. Note node_modules seeding policy for wrapper work
(junction-free copy; no npm install; lockfile byte-identical).

## DoD (each item = runnable command + expected result)

1. <command> → <exact expected output / exit code>
2. ...
   Gates run by the coordinator (never worker self-reports); wrapper gates
   in PowerShell; CLI-style smokes never in Git Bash. UI claims need native
   Electron evidence + inspected screenshot per AGENTS.md.

## Gates (binding)

- Focused: <command(s)>
- Full: <command(s)>
- Integration policy: <e.g. guarded local squash onto local master with
  exact parent/path-list/tree-identity checks>

## Open questions

List every owner decision, or "None — see DECISIONS.md D-...". A plan is
dispatchable only at zero open questions for its slice.

## Evidence (appended at completion)

Command / exit / key output / head SHA per DoD item; attempt timeline with
model+effort labels; assumptions adopted; revised-plan SHA-256.
