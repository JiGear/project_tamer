# SPEC-R2-4 — Base Meta + SaveGame

Source of truth: Notion **"코어 시스템 상세"** §5; `DT_TrainerUpgrade`.
Scope (2주 minimal): **2 unlocks** — 코스트 예산 +1, 시작 로스터 확장. Art excluded.

## Context / reuse
`BPC_Party` (cost budget), `RunSubsystem` (applies unlocks at run start),
`WBP_Base`.

## Tasks
1. **SaveGame (BP)** — persist Essence + unlocked upgrade ids.
2. **Base upgrade panel** — `WBP_Base` lists `DT_TrainerUpgrade` rows; buy with
   Essence → mark unlocked.
3. **Apply on run start** — `RunSubsystem` reads unlocks: `MaxCostBudget +1` on
   `BPC_Party`; expand starting-monster roster options.

## DoD (PIE)
Buy 코스트 예산 +1 with Essence; it persists across sessions; the next run's party
budget = 8; roster unlock reflects in the Base starter pick.

## Notes
Aggressive = these 2 unlocks only; unreal-mcp per D-0016; one writer per asset.
