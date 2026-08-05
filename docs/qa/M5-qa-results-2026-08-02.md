# M5 QA Results — 2026-08-02

Source: owner-completed Google Sheet QA checklist reviewed on 2026-08-02.

## Result summary

| Result | Count | Meaning |
|---|---:|---|
| Pass | 11 | Owner PIE-confirmed, including BossPhase, boss HP bar, result windows, and restart |
| Fail | 0 | No currently open failure in the completed QA scope |
| Not implemented | 2 | Items 5 and 6 |
| Unchecked | 1 | Remaining non-blocking/manual observation |

## Failed items and corrective state

| QA item | Observed failure | 2026-08-02 action | State |
|---|---|---|---|
| 3. Boss phase display | No BossPhase UI appeared | Restored the missing `SetBossData` execution chain and corrected the boss-name input | **Pass — owner confirmed phase display** |
| 4. Boss HUD lifecycle | Boss panel/HP did not update correctly | `HealthPercent > 0` now updates and shows the panel; `HealthPercent == 0` sets it to `Collapsed` | **Pass — owner confirmed boss HP bar**; death hide remains in final regression |
| 14. Final regression | `VICTORY` / `DEFEAT` result window did not appear | Reconnected `WBP_TamerHUD.ShowMatchResult → WBP_Result.ShowResult → SetText`, then added `SetVisibility(Visible)` to reveal the initially collapsed result widget | **Pass — owner confirmed VICTORY, DEFEAT, and `Enter` restart** |

## Superseded or deferred criteria

- Previous item 7 (`Tab` cycles selected member) is obsolete under D-0022.
  Replace it with: **HUD shows a maximum of five party rows; `Tab` pages
  slots 1–5 ↔ 6–9 without changing the selected party member.**
- Item 5 is now authored but awaits its new owner PIE gate. Keys `1`–`9`
  select only occupied slots, `0` selects all party members, Middle Mouse
  refreshes the hostile lock-on target, and `BPC_Command` filters recipients
  by the selected index (`-1` means all).
- Item 6 remains an R2 economy feature: unlocked summed-cost capacity starts
  at 3 and grows to the hard cap 9.
- Item 12 is not maintained as a rigid checklist. The owner reports subjective
  presentation/game-feel issues as they appear.

## Next verification-sized PIE check

Result flow QA is complete. The next checkpoint is the authored D-0022 control
flow: selected-member-only Q/E/R, `0` all-party commands, Middle Mouse lock-on,
and five-row `Tab` paging without a selection change. The current three-member
roster is expected to show an empty second HUD page.
