# Tamer Development Journal

This directory is the evidence-backed daily memory for Tamer development.
Future AI sessions use it with `SESSION.md`, `ROADMAP.md`, active milestone
files, asset timestamps, and Unreal logs. It does not contain host PC, BIOS,
driver, or blue-screen troubleshooting.

## Index

| Day | KST date | Milestone/flow reached | Exact next flow |
|---|---|---|---|
| [Day 1](day-01-2026-07-22.md) | 2026-07-22 | M0 foundation through M3 command-state foundation | Continue party/command component wiring |
| [Day 2](day-02-2026-07-23.md) | 2026-07-23 | M1–M2 PIE-verified; M3-4B accepted | M3-4C command-aware service/BT |
| [Day 3](day-03-2026-07-24.md) | 2026-07-24 | M3-4C complete; M3-4D-2 lifecycle authored | Correct BTT death-branch completion paths |
| [Day 4](day-04-2026-07-25.md) | 2026-07-25 | M3-4D Allied revival PIE works | Reconcile `[BPC_Party] 1`, then verify no duplication |
| [Day 5](day-05-2026-07-26.md) | 2026-07-26 | Independent MJ prompt and asset-spec pipeline tooling verified | Resume M3 party-count/feedback gate; select an MJ `sref` before the first real asset run |
| [Day 6](day-06-2026-07-28.md) | 2026-07-28 | M3 compile-clean and owner PIE-verified complete | M4 step 1: derive melee/ranged enemy variants |
| [Day 7](day-07-2026-07-29.md) | 2026-07-29 | M4 enemy variants, boss phases, and waves through Victory | Add match-end guard and Trainer-death Defeat |
| [Day 8](day-08-2026-07-30.md) | 2026-07-30 | M4 Victory/Defeat flow owner-PIE-verified complete | M5 step 1: minimum readable UI contract |
| [Day 9](day-09-2026-07-31.md) | 2026-07-31 | M5 live party/Down-Revive + selection HUD PIE passed; R1 data layer verified | Skill 1 cooldown consume/countdown/HUD PIE, then Skill 2 and boss phase |
| [Day 10](day-10-2026-08-01.md) | 2026-08-01 | M5 Skill2, live boss phase, and party selection 1–7/Tab authored/compile-clean | Run the deferred M5 PIE checklist when the owner returns, then tune |
| [Day 11](day-11-2026-08-02.md) | 2026-08-02 | M5 QA reconciled; BossPhase HUD execution/lifecycle repaired | Re-PIE boss items 3/4/14, then five-row paging and selective lock-on commands |
| [Day 12](day-12-2026-08-05.md) | 2026-08-05 | Recent combat order reconciled with Notion; C05 implementation order fixed | Close M5/D-0022 PIE, then author the canonical command event |
| [Day 13](day-13-2026-08-06.md) | 2026-08-06 | M5/D-0022 recipient and selection-preservation baseline owner-PIE passed | Create C05 canonical command Enums, then `S_TamerCommandEvent` |
| [Day 14](day-14-2026-08-07.md) | 2026-08-07 | A02 target clips regenerated; Idle/Move/Jump and explicit action events wired; audit 8/8, UBT and all Blueprints compile-clean | Reopen Editor and visually confirm Idle/Jump/Death in the deferred consolidated PIE pass |
| [Day 15](day-15-2026-08-08.md) | 2026-08-08 | Q01 audio, Episode 1 dressing/ambience/leaf, and route presentation integrated; all automatic gates clean | Create a finite pause-safe route-confirm Niagara, then consolidated PIE |
| [Day 16](day-16-2026-08-13.md) | 2026-08-13 | T01 Tripo collection/validation/Unreal staging bridge offline and mock gates pass | Collect the first real no-cost/owner-approved candidate, then perform its Editor import review |

## Entry Contract

Each workday entry must state:

1. KST date and Day number.
2. Starting and ending milestone/flow cursor.
3. Authored work, separated from compile-clean and owner PIE-verified work.
4. Evidence: asset paths/timestamps, commands and exit codes, editor/build/PIE
   log excerpts or owner confirmation.
5. Incomplete and residual work.
6. One exact next flow that can be compared with the next session's plan.
7. Portfolio candidates: problem, implementation, result, learning, and
   screenshots or captures still needed.

If documents disagree, inspect the underlying evidence and update all stale
cursors. Never resolve a conflict from conversational memory alone.
