# SPEC-RELIC — 유물 (Relic)

Source of truth: Notion **"10. 유물 시스템"** · `DT_Relic`.
Scope: 유물 시스템 — **최대 4슬롯 큐레이션**, run 한정 패시브. **우선순위 Tier 1.**
Art excluded.

## Context / reuse
`RunSubsystem`/`RunState`(유물 슬롯), 전투·경제·포획 훅. `DT_Relic` + `S_RelicRow`
(order-data-layer).

## Tasks
1. **데이터** — `DT_Relic` import + `S_RelicRow`.
2. **인벤토리** — `RunState`에 유물 **최대 4**. 4개 찼을 때 새 유물 획득 시
   **교체/버리기 선택**(`WBP_Relic`).
3. **효과 적용** — `Effect` 키 → 패시브 모디파이어 매핑. 예:
   `OnKillPartyHeal`(처치 시 회복) · `EssenceGainUp` · `CaptureChanceUp` ·
   `XPGainUp` · `CostBudgetPlus1`(코스트 용량 +1) · `FormlessThresholdMinus1`.
4. **획득** — Elite/보스/상점/이벤트 → 유물 제시 UI.
5. **HUD** — 보유 유물(최대 4) 표시.

## Demo subset (DemoIncluded=TRUE)
뼈 부적 · 정수 목걸이 · 균열난 포획구 · 위시플라워 꽃잎 · 왕관 조각(전설·코스트 +1).

## DoD (PIE)
유물 획득 → 효과 적용(왕관 조각 = 코스트 용량 +1, 뼈 부적 = 처치 시 회복 확인);
4슬롯 캡 강제(초과 시 교체 프롬프트); 원정 종료 시 소멸.

## Notes
run 한정(원정 종료 시 클리어). 증강(파티 방향)과 층 분리 — 유물 = 소소 패시브.
unreal-mcp per D-0016.
