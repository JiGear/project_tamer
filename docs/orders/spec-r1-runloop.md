# SPEC-R1-2 — Run Loop State

Source of truth: Notion **"코어 시스템 상세"** §1/§4/§5, **"통합 설계"** §4-1/§5.
Scope: minimal run state machine `Base(거점)→Expedition→Zone→Result→Base`.
Art excluded. Schedule: 2주 aggressive.

## Context / reuse
Blueprint **GameInstanceSubsystem** `RunSubsystem` holds run state; reuse map
loading (`L_TamerLab` as zone template) and `BPC_Party` for the carried party.
No C++ (D-0018).

## Tasks
1. **Enums/struct** — `E_RunPhase`(Base, MapSelect, Zone, Result).
   `S_RunPartyMember` (MonsterId, Level, XP) and `S_RunState` (CurrentNode,
   Party, Gold, RunSeed, AugmentsOwned, RelicsOwned[max 4], EquippedWeapon).
   These fields are the shared prerequisite for augment, relic, and weapon
   specs; do not create parallel per-system run-state owners.
2. **RunSubsystem (BP)** — `StartRun` (init party from selected starters + seed),
   `AdvanceToNode`, `EndRun(bRetreat)` → persist 정수 to meta SaveGame stub, clear
   run-scoped state.
3. **Base (전초기지) minimal** — `WBP_Base` with 원정 시작 button + starting-monster
   pick; on start → MapSelect.
4. **Result** — `WBP_RunResult` (정수/로어 정산, 후퇴 vs 완료) → back to Base.
5. **Party carry** — party persists across zones within a run via `S_RunState`;
   reset on run end.

## DoD (PIE)
Start run from Base → MapSelect → (stub zone) → Result → Base; party carries
between zones; retreat keeps 정수 (verify via log/counter).

## Notes
Reuse-first; SaveGame minimal (정수 only here; full meta in SPEC-R2-4). unreal-mcp
per D-0016.
