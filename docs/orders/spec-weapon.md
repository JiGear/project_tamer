# SPEC-W — 비비 무기(장비) — 단검 우선

Source of truth: Notion **"11. 트레이너(비비) 무기 시스템"** · `DT_Weapon`.
Scope: 비비의 무기 시스템 구현. **단검(WPN_Dagger) 먼저**(단순·QA 적음). 나머지
(새총·슈트·지팡이·채찍)는 후속. **우선순위 Tier 1.** Art excluded.

## Context / reuse
`BP_Trainer`(비비 — 이미 health 보유, **사망=패배** M4 구현). 플레이어 입력
(LMB/RMB · `Space` 회피). `DT_Weapon`(무기 데이터).

## Tasks
1. **무기 컴포넌트** — `BP_Trainer`에 장착 무기 1개. `DT_Weapon` 행을 읽어 스킬셋
   구성. 첫 구현 = **단검 하드코딩**(시작 무기).
2. **단검 (Striker)** — 근접 플레이어 스킬:
   - LMB = 기본 근접 타격 · RMB/특수 = 고화력 근접(`MeleeBurst`) · `Space` 회피 연계.
   - 근접이라 **비비 노출 = 고위험**(비비 사망=게임오버와 직결).
3. **장착/선택** — 원정 시작 시 언락된 무기 중 선택(§거점). 첫 구현은 단검 고정.
   D-0024 임시 경제값에서 단검은 시작 무기(`UnlockCost=0`), 새총은
   후속 해금(`UnlockCost=150`)이다.
4. **비비 사망 = 게임오버** — 기존 트레이너-사망=패배 재사용.

## DoD (PIE)
비비가 단검을 들고 LMB/RMB 근접 스킬로 피해를 줌; 회피 동작; 비비 사망 시 run 종료.

## Notes
**단검만 우선.** 나머지 무기는 후속 pass(새총 원거리·포획 / 슈트 탱·넉백 / 지팡이
힐 / 채찍 디버프). 무기 = 무속성(상성 초월). 밸런스 수치 = 플레이 후. unreal-mcp
per D-0016; one writer per asset.
