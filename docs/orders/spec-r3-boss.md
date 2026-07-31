# SPEC-R3-3 — Toto Boss (Episode 1)

Source of truth: `보스기획서_김지홍.pdf`, Notion **"캐릭터 시트"**, **"전투 시스템
상세"**. Scope: telegraph + weak window + environment(골절) + 2 phases +
처치/정화 choice + minimal 정화 mini-game. Reskin, don't rebuild. Art excluded.

## Context / reuse
`BP_EnemyBoss` + `BossPhase` (reskin as **토토**); `DT_Skill`
(`SK_Charge`/`SK_MaulSlash`/`SK_SpikeBurst`/`SK_BladeStorm`).

## Tasks (priority order — cut low ones if time)
1. **Phase 1 patterns** — 연속 할퀴기(기본), 돌진(`SK_Charge`), 도약, 가시방출,
   뼈 투척. Data via `DT_Skill`.
2. **Environment 골절** — a placeable 뼈 탑 object; luring 돌진 into it applies
   **골절** (stat↓ + 3s stun = attack window). **[핵심 공략 — 우선 구현]**
3. **Telegraph** — pre-cast range indicator + wind-up on 돌진/도약/가시방출.
4. **Weak window** — expose a weak point after set patterns → crit + soothe.
5. **Phase 2 (HP50%)** — reuse `BossPhase`: 방어↑, 칼날 바람(`SK_BladeStorm`),
   스켈레톤 소환(HP30%), 최후의 저항(HP5%). (subset OK under time pressure)
6. **처치/정화** — on defeat, offer 처치(정수) or 정화(mini-game: succeed N
   telegraphs → capture 토토 SS; fail → 처치).

## DoD (PIE)
Toto runs Phase1→Phase2 at HP50%; 돌진→뼈 탑→골절 works; on defeat the
처치/정화 choice appears; 정화 success adds 토토 to the party, fail → kill + 정수.

## Notes
Art placeholder; if time-constrained prioritize 돌진/골절/phase/처치·정화 over the
full pattern list; unreal-mcp per D-0016; one writer per asset.
