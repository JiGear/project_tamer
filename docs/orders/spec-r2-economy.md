# SPEC-R2-3 — Economy (Gold / Essence)

Source of truth: Notion **"코어 시스템 상세"** §4. Scope: two currencies —
Gold(run-scoped) / 정수 Essence(meta). Art excluded. Schedule: 2주 aggressive.

## Tasks
1. **Currencies** — `Gold` in `RunState` (run-scoped); `Essence`(정수) in meta
   SaveGame (SPEC-R2-4 owns persistence).
2. **Gains** — Gold from clears/events; Essence from kills, capture-fail, boss
   drop.
3. **Spend** — Rest/shop node spends Gold (reroll, minor upgrades); Essence is
   spent at Base (SPEC-R2-4).
4. **HUD** — Gold/Essence counters on `WBP_TamerHUD` / map / base.

## DoD (PIE)
Gold rises on clear and spends at rest; Essence accrues and **persists after run
end (retreat)**.

## Notes
Minimal for aggressive scope; unreal-mcp per D-0016.
