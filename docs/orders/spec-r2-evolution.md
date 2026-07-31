# SPEC-R2-1 — Evolution (XP → form swap)

Source of truth: Notion **"코어 시스템 상세"** §2; `DT_Monster` EvoStages/EvolveXP.
Scope: deployed-monster XP → threshold form-swap (same species/cost, ×1.6/stage).
Art excluded (placeholder evolved visual). Schedule: 2주 aggressive.

## Context / reuse
Reuse the `BossPhase` form-swap pattern for the transition. `RunState` party
holds per-member XP/level. **Not** a merge system.

## Tasks
1. **XP gain** — a deployed member gains XP on kill involvement
   (`target cost × base`); store per member in `RunState`.
2. **Threshold** — at `EvolveXP` (1→2폼 100, 2→3폼 누적 250), flag evolvable.
3. **Form swap** — apply **×1.6/stage** to BaseHP/Attack; swap skills/visual
   (placeholder); reuse BossPhase-style transition. Cost unchanged.
4. **Rest confirm** — `WBP_Rest` lets the player confirm evolution for evolvable
   members.

## DoD (PIE)
A deployed monster gains XP; at the threshold it becomes evolvable; rest confirm
applies ×1.6 stats and the (placeholder) new form; cost is unchanged.

## Branch data (정합성 감사 C-3)
- 진화 분기(2갈래 폼)는 데이터 표현 필요: 진화형을 별도 행(`MON_xx_A`/`MON_xx_B`) +
  `EvolveToA`/`EvolveToB` 참조, 또는 `DT_Evolution`(From·Xp·OptionA·OptionB).
- 폼별 `Role`/`Element`/`Skill`이 달라질 수 있어 **시너지 카운트가 토글**됨(조합 상호작용).
- 데모 = 다람쥐·참새 각 1분기. 현재 `DT_Monster.EvoStages/EvolveXP`는 선형 정보만이므로 이 분기 필드를 추가한다.

## Notes
Art placeholder for evolved form; unreal-mcp per D-0016.
