# SPEC-R1-5 — Capture (확률 뽑기 + 선택 + 포획마크)

Source of truth: Notion **"4. 포획 시스템 상세"** → §개정 (2026-07-31) 확정.
Scope: at zone clear, a **Class-weighted random pool** of defeated monsters is
offered; player picks within cost budget; **capture marks** raise a target's
appearance chance (tiered), a **master mark** guarantees it. Art excluded.
Schedule: 2주 aggressive.

> **폐기** — 이전 초안의 진정(soothe) 게이지 및 보스 정화 미니게임은 사용하지 않는다.

## Context / reuse
`E_TamerTeam` (Hostile→Allied flip) · `BPC_Party` (cost budget) · `DT_Monster`
(`Class`, `Cost`) · in-run shop / Setting (SPEC-R2-3/R2-4).

## Tasks
1. **Track defeated set** — record the `DT_Monster` row of each enemy killed in
   the zone encounter (SPEC-R1-4 `OnZoneCleared`).
2. **Random candidate roll** — at clear, each defeated monster appears in the
   capture pool with its **Class base chance** (초안: C 60 / B 45 / A 30 / S 15 /
   SS·Boss 5 %). All > 0. Store `CaptureBase` per Class (data/const).
3. **Capture mark component** — a mark can be attached to a target during combat
   (`ApplyMark(target, tier)`). At roll time a marked target gets a large chance
   bonus **only if `markTier >= target requiredTier`** (C·B=하급 / A·S=중급 /
   SS·Boss=상급). Below-tier marks give no/negligible bonus.
4. **Master mark** — attaches to any target and forces **100% appearance**.
   High rarity; **not purchasable in Setting** (in-run rare acquisition only).
5. **Candidate select UI** — `WBP_Capture` lists the rolled candidates; player
   picks within **remaining cost budget**; flip team Hostile→Allied and
   `BPC_Party.RegisterMember`; unpicked → 정수. Party members may be swapped out.
6. **Boss** — same pipeline (low base + 상급/master mark). Capturing the boss =
   the **정화 (good-ending)** outcome; leaving/killing it = **처치** (정수).

## DoD (PIE)
Clearing a zone rolls a Class-weighted candidate pool; picking flips a candidate
to Allied within cost budget; over-budget requires a swap or is blocked; a
매칭 tier mark greatly raises its target's appearance; a below-tier mark does not;
the master mark guarantees appearance; a boss can be captured only with 상급/master.

## Notes
Aggressive demo — 하급/상급 marks only; master mark = flagged (rare drop), minimal
or cut. Probabilities/tiers are 초안 — tune in SPEC-P. unreal-mcp per D-0016.
