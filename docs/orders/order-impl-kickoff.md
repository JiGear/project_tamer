# Order — 구현 착수 순서 (Implementation Kickoff)

2026-08-01. GPT 구현 착수용 **우선순위 시퀀스**. 기획·데이터·명세가 준비된 상태에서
이 순서로 진행한다. D-0024에 따라 구현을 막는 가격/수치는 명시적인
임시값을 데이터에 두고, 정식 밸런스 패스에서 교체한다.

## 우선순위 (오너 확정 2026-08-01)

### 즉시 삽입 — Combat v0.5 세로 슬라이스

기존 Tier 1의 대규모 데이터 재-import보다 먼저, 현재 플레이 가능한 M5 전투 위에서
핵심 재미를 가장 작은 범위로 검증한다.

1. M5 3인 기준선 및 D-0022 선택/전체 명령·Tab 페이징 PIE 마감
2. `order-combat-v05.md` Step 1 — Notion 정본 기반 공통 명령 이벤트
3. Step 2 — 같은 종 테스트 개체 2마리 + `WindRush` + 쿨타임/피드백
4. 오너 PIE 손맛·가독성 확인 후에만 Step 3 Link(F) 또는 Tier 1로 이동

이 삽입은 전체 데이터 레이어를 기다리지 않는다. 늑대 2마리는 고정 테스트 데이터로
구성하고, 기존 Q/E/R·BT·HUD를 재사용한다. 데이터 재-import는 Unreal Enum/Struct
선행 에셋이 저장된 뒤 독립적으로 재개할 수 있다.

### Tier 1 (먼저)
1. **데이터 레이어 재-import** — `order-data-layer.md` §데이터 스키마 개정(2026-07-31)
   반영. `E_Role→E_Function`, `E_Origin`/`E_Tier` 신설, `DT_Monster` 30행 재구성,
   `DT_Synergy` 재작성, `DT_Evolution`/`DT_Relic`/`DT_Weapon` 신규 import.
2. **증강** — `spec-r3-augment.md` (분노/탐식 6, 3택 1시점).
3. **유물** — `spec-relic.md` (4슬롯, 데모 5).
4. **장비(무기)** — `spec-weapon.md` (**단검 우선**; 나머지 무기 후속).

### Tier 2 (QA·검증 많음 → 뒤로)
5. **펫 BT** — 기존 `BT_LearningAI` 재활용/확장. 종족·기능·스킬·시너지 반영.
   행동 검증(추적/공격/명령/포지션) QA 집중.
6. **스킬 구현** — 몬스터 `Skill1/2` (전조·범위·쿨·상태이상, `DT_Skill`). 전조·약점·
   피격 판정 QA 집중. (신규 `spec-skill` 필요 시 후속 발행)

### 후순위
7. **도감** (우선순위 낮음).
8. **규율/Discipline** (1회차 완성 후) — `DT_Discipline` 신규.

## 병행 필수 (데모 코어)
- `spec-m5-wiring`(런타임 wiring·셸) + `spec-r1-{runloop,map,zone,capture}`은 데모의
  뼈대라 Tier 1과 병행. R2(진화·상성·시너지·재화·거점)·R3(보스=토토·스토리)로 이어짐.

## 진행 원칙
- 각 spec의 **DoD·PIE 검증**. 아트 제외(플레이스홀더).
- unreal-mcp(D-0016) 우선, one writer per asset. Day별 devlog 기록(D-0011).

## 준비 상태 (참조)
- 데이터 정본 — `docs/data/*.csv` + `README.md`.
- struct/enum 정본 — `order-data-layer.md` §데이터 스키마 개정.
- 기획 정본 — Notion "📑 00. 기획 인덱스" → 각 시스템 문서.

## 실행 프리플라이트 — 2026-08-02

- CSV 정본은 개정 스키마까지 준비됨: Monster 30, Synergy 14, Evolution 20,
  Relic 19, Weapon 5, Augment 15, Skill 12, TrainerUpgrade 11. Relic은
  `Value` 임시 수치 열을 포함하고, 코스트 업그레이드 6단계는 기본 3에서
  하드캡 9까지 정확히 도달한다.
- 라이브 Unreal은 아직 이전 스키마: `DT_Monster` 21행
  (`E_Rarity/E_Class/E_Role`)과 `DT_Synergy` 8행. 제거 예정 Enum의 직접
  referencer는 `S_MonsterRow`뿐이며, 그 Struct의 referencer는
  `DT_Monster`와 `BP_DataLayerSmokeTest`로 한정된다.
- 자동 CSV 프리플라이트 `scripts/validate-data-layer.ps1`을 추가했다.
  헤더·행 수·중복 키·Enum 값·참조 키는 모두 정합한다.
  `ZONE_01.NodeType=Start`는 D-0023에 따라 런 최초 진입 전투 노드로
  확정됐다. 검증기는 통과하며, Unreal `E_NodeType` 에셋에 `Start`를
  추가·저장한 뒤 DataTable 임포트를 진행한다.
- Unreal MCP에는 Blueprint User Defined Enum/Struct의 필드 자체를 생성·
  교체하는 안전한 도구가 없으므로, 새 Enum/Struct가 에디터에서 저장된
  뒤 DataTable 재-import와 행 검증을 자동 재개한다. 기존 테이블에 최신
  CSV를 강제 import하지 않는다.
