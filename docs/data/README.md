# Tamer — DataTable 스키마 & Enum 레퍼런스

프로토타입 데이터 준비용 CSV. UE DataTable import 시 각 CSV 헤더에 맞는 Blueprint User Defined Struct를 먼저 만들고 `Row Structure`로 선택해 import한다. 첫 `Name` 열 = 행 키(구조체 필드에 중복 금지).
설계 원본: Notion **"스토리 × 로그라이크 통합 설계 (P.A.T.I 기반)"** 및 하위 문서.

임포트 전 검증:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/validate-data-layer.ps1
```

성공 기준은 `DATA_LAYER_OK`와 exit code 0이다.

## CSV 목록

| 파일 | 용도 | 행 |
| --- | --- | --- |
| `DT_Monster.csv` | 몬스터 30 (속성·종족·기능·티어·코스트·Hidden·스탯·진화타입·스킬) | 30 |
| `DT_Synergy.csv` | 시너지 (종족 8 + 기능 5 + 무형) | 14 (데모=1) |
| `DT_Evolution.csv` | 진화 (분기/선형·XP·폼) | 20 |
| `DT_TypeChart.csv` | 속성 상성 (물>불>풀; 무=중립, 행 없음) | 6 |
| `DT_Zone.csv` | 구역/원정 노드 (Ep1 카운터 배치) | 5 |
| `DT_TrainerUpgrade.csv` | 거점 정수 해금 (코스트 3→9 포함) | 11 |
| `DT_Augment.csv` | 욕망 증강 (5욕망 × 3) | 15 (데모=6) |
| `DT_Skill.csv` | 스킬 상세 (전조·범위·배율·쿨·상태이상) | 12 |
| `DT_Relic.csv` | 유물 (최대 4 보유·교체, `Value` 임시 수치) | 19 (데모=5) |
| `DT_Weapon.csv` | 비비 무기 (교체형) | 5 (현재 DemoIncluded=1) |

## Enum

- `E_Element` — Grass / Water / Fire / Neutral  *(무=상성 초월: 전 속성 ×1.0, 할당 가능·최종보스도)*
- `E_Tier` — C / B / A / S / SS  *(위협·희귀 등급; 구 `Class` 열 개명)*
- `E_Origin` — Critter(소동물) / Beast(야수) / Avian(조류) / Aqua(수생) / Slime(슬라임) / Iron(무쇠) / Spirit(정령) / Boss(보스)
- `E_Function` — Striker(근접딜) / Ranger(원거리) / Debuffer(디버퍼) / Mender(힐러) / Vanguard(개시자)  *(구 `E_Role` 대체)*
- `E_Desire` — Wrath(분노) / Gluttony(탐식) / Fear(공포) / Pride(교만) / Greed(탐욕)
- `E_NodeType` — Start / Battle / Elite / Event / Rest / Augment / Boss
  - `Start`는 매 런에서 최초로 진입하는 첫 전투 노드다. 안전 로비가
    아니며 `MonsterSet`을 가질 수 있다.
- `E_SkillType` — Melee / MeleeAOE / Ranged / AOE / Charge / Channel / Buff / Debuff / DoT / CC

## 규칙

- **시너지** = 종족(Origin) × 기능(Function). 유닛 = **종족 1 + 기능 1**. 임계 — 종족 2/3, 기능 2/4, 보스 1/2, 무형 2/3.
- **무(Neutral)** = 상성 초월(전 속성 ×1.0). **무쇠 origin·두더지 등이 가짐**(전용 아님). **무형 시너지** = 무속성 스택 시 역상성 무시→모든 공격 유리.
- **진화** = `EvoType`(Terminal / Linear / Branch). 상세 = `DT_Evolution`. **분기** = 역할 전환. **종결 = 큰 몬스터**(강한 baseline·초반 캐리) + 힐러 + 보스.
- **Hidden** = 희귀·강함·진화 1개 (고슴도치·화산늑대·불꽃매·심연문어·물슬라임·용광로골렘).
- **코스트** = 종 속성(진화 무관). 파티의 해금 코스트 용량은 기본 3,
  재화 업그레이드로 최대 9까지 성장한다(D-0021). 배치 가능 여부는
  편성된 몬스터 코스트 합계로 판정한다.
- **성장 3축** = 증강(파티 방향·`DT_Augment`) / **유물(최대 4 보유·`DT_Relic`)** / **무기(비비 교체형·`DT_Weapon`, 비비 사망=게임오버)**.
- **DemoIncluded=TRUE** 행만 2주 데모 대상. 거리(Range)·이속 = UE cm.
- `DT_Monster.Skill1/2` = 현재 표시명(`SK_id` 통일은 `DT_Skill` 확장 시).
- 가격과 `DT_Relic.Value`는 D-0024에 따른 임시 밸런스다. 효과별 단위와
  교체 기준은 `BALANCE_TEMP.md`를 따른다.
