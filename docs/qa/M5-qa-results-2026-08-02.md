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

## D-0022 owner PIE evidence — 2026-08-06

The owner confirmed the three-member command-recipient baseline in PIE:

- `1 → E`: only member 1 followed the Trainer.
- `2 → Middle Mouse Button → Q`: lock-on succeeded and only member 2 attacked.
- `0 → Middle Mouse Button → Q`: all three members attacked the target.
- `0 → E`: all three members followed the Trainer.
- `3 → R`: only member 3 returned to `FreeHunt`.
- With no valid target, Middle Mouse displayed `NO LOCK-ON TARGET` without a
  runtime error.
- After selecting member 2 and paging with `Tab`, `E` still affected only
  member 2, proving that paging preserved the effective selection.

This closes the D-0022 recipient/selection baseline required before C05. The
owner did not separately report the visual contents of the empty 6–9 page or
press every empty key 4–9; those remain M5 presentation/regression residuals
and are not recorded as passed.
