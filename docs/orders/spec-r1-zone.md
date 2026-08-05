# SPEC-R1-4 — Zone Combat Integration

Source of truth: Notion **"코어 시스템 상세"** §1, **"전투 시스템 상세"**;
`DT_Zone` / `DT_Monster`. Scope: a Start or Battle node spawns the zone's monster set and,
on clear, hands off to capture. Art excluded. Schedule: 2주 aggressive.

## Context / reuse
`BP_WaveManager` (spawn points, wave data, alive-count/clear polling, Victory) ·
`BP_EnemyMelee`/`BP_EnemyRanged` · `E_TamerTeam`. Reuse the existing spawn/BT
contract.

## Tasks
1. **Zone loader** — read the `DT_Zone` row for the current Start/Battle node (element,
   MonsterSet); configure a `WaveManager` instance to spawn those `DT_Monster`
   rows as **Hostile**.
2. **Data-driven enemy init** — a unified `BP_Monster` (or existing enemy BPs)
   reads `S_MonsterRow` on spawn to set HP/Attack/Range/Speed/Element/Skills.
3. **Clear detection** — reuse the WaveManager alive-count/clear polling; on
   clear fire `OnZoneCleared` → capture step (SPEC-R1-5).
4. **Aggressive scope** — **1 encounter per Battle node** (not the full 3-wave
   stage) for the demo.

## DoD (PIE)
A Battle node spawns the correct `DT_Zone` monster set with data-driven stats;
clearing triggers `OnZoneCleared`.

## Counter-loop (조합 코어 — 카운터 공급)
- `DT_Zone` Ep1 배치는 **지배 속성(풀) + 오프속성 구역(불/물)** 으로 구성 → **오프속성 구역이 카운터 유닛 공급처**. 예: 잿불 오솔길(Fire) 에서 **불 유닛을 잡아 토토(Grass) 카운터**.
- 존 몬스터셋은 `DT_Zone.MonsterSet`(그 구역 속성 위주)에서 스폰 → 플레이어의 포획 대상 풀을 결정.
- 상성 적용은 SPEC-R2-2(TypeChart). 여기선 **속성별 스폰**만 보장.
- **존 속성 원칙** — 각 존 = **단일 속성 위주, 많아야 2속성**(랜덤 전속성 혼합 금지). 노드 속성 아이콘 상시 표시 → 정찰 시스템 없음.
- **엘리트 분기(Ep2/Ep3)** — 중반 분기 = 골렘 길목(Elite) / 괴조 길목(Elite) / 안전 길목(비-Elite). Elite 코스 = 엘리트 확정/고확률 포획 + 유물, `Elite→휴식→보스` 버퍼. 안전 코스 = 포획 물량 + 상점 + 재화/증강(정찰 아님). 상세 = 코어 시스템 "맵 개정".

## Notes
Art = placeholder meshes; reuse spawn/BT; unreal-mcp per D-0016.
