# SPEC-R2-4 — Base Meta + SaveGame

Source of truth: Notion **"코어 시스템 상세"** §5; `DT_TrainerUpgrade`.
Scope (2주 minimal): **2 unlocks** — 코스트 예산 +1, 시작 로스터 확장. Art excluded.

## Context / reuse
`BPC_Party` (summed-cost capacity: default 3, hard cap 9), `RunSubsystem` (applies unlocks at run start),
`WBP_Base`.

## Tasks
1. **SaveGame (BP)** — persist Essence + unlocked upgrade ids.
2. **Base upgrade panel** — `WBP_Base` lists `DT_TrainerUpgrade` rows; buy with
   Essence → mark unlocked.
3. **Apply on run start** — `RunSubsystem` reads unlocks: current unlocked
   cost capacity starts at 3, each applicable upgrade adds 1, and the result is
   clamped to the hard cap 9; expand starting-monster roster options. The data
   contains six sequential `MaxCostBudget +1` rows; their Essence prices are
   provisional under D-0024.
4. **Deployment validation** — admit a monster only when the sum of deployed
   monster `Cost` remains within the current unlocked capacity. A 1-cost-only
   party can reach nine members only after capacity 9 is unlocked.

## DoD (PIE)
Buy 코스트 예산 +1 with Essence; it persists across sessions; the next run's
party capacity changes from 3 to 4; repeated upgrades never exceed 9; roster
unlock reflects in the Base starter pick.

## Notes
Aggressive = these 2 unlocks only; unreal-mcp per D-0016; one writer per asset.
