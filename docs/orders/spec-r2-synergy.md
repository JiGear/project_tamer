# SPEC-R2-5 — Synergy (조합 트레잇)

Source of truth: Notion **"8. 조합 (파티 빌드) 시스템 상세"**; `DT_Synergy`
(demo: 풀·원거리 2). Scope: count the active party's Element/Role tags, activate a
synergy at its threshold, apply the buff. Art excluded. Schedule: 2주 aggressive.

> **우선순위 #2 (조합/몸통)** — 포획으로 얻은 마물을 의미 있는 빌드 선택으로 만든다.
> Demo = **2 synergies only** (`SYN_Grass`, `SYN_Ranged`), Tier1(임계 2)만.

## Context / reuse
`BPC_Party` roster · `S_MonsterRow` (`Element`, `Role`) · `DT_Synergy`.

## Tasks
1. **Tag counting** — on any party change, count each `Element` and `Role` tag
   across the **active party** (read each member's `S_MonsterRow`).
2. **Threshold check** — for each `DT_Synergy` row: `count >= Tier1Count` →
   apply `Tier1Effect`; `count >= Tier2Count` → `Tier2Effect` (higher wins).
3. **Apply effect (demo)** — `SYN_Grass` 2 = 초당 체력 재생(party regen) ·
   `SYN_Ranged` 2 = 사거리↑(Ranged 유닛). Implement as party/unit modifiers that
   toggle on activation/deactivation.
4. **HUD** — a minimal `WBP_SynergyBar`: active synergies + current count.

## DoD (PIE)
Forming 풀 2 activates regen; 원거리 2 activates the range boost; removing a unit
deactivates its synergy; the HUD reflects active synergies and counts.

## Notes
Full synergy set (불/물/탱커/근접딜/견제/서포트 + Tier2) is post-demo. Each unit
contributes **Element 1 + Role 1** (two traits). unreal-mcp per D-0016.
