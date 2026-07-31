# SPEC-R3-1 — Desire Augments

Source of truth: Notion **"욕망 증강 시스템"** (+ 데모 밸런스 패스 v1); `DT_Augment`
(6 `DemoIncluded=TRUE` rows). Scope (2주 minimal): **1 augment node**, 3-of-6
random, apply 분노/탐식 effects. Art excluded.

## Context / reuse
`RunState.AugmentsOwned`; combat/capture hooks from R1/R2 specs. Guardrail
constants (radius/threshold) per the balance doc.

## Tasks
1. **Node → `WBP_Augment`** — offer **3 random of the 6** `DemoIncluded` rows;
   pick 1.
2. **Apply effect** — map `DT_Augment.Effect` → a run-scoped modifier:
   파열(on-kill AOE ×1.0, r250, no re-explode) · 폭주(HP≤50% +30% atk) ·
   처형(HP≤20% +50% dmg) · 포식(on-kill +2% party maxHP) ·
   급성장(captured monster +1 evolve, excl. final) · 위장의 심연(XP +40%).
3. **Store & apply** — add to `RunState.AugmentsOwned`; evaluate in the relevant
   combat/capture/XP hooks; **run-scoped** (cleared on run end).

## DoD (PIE)
The augment node offers 3; picking applies the effect (verify 파열 on-kill AOE and
급성장 instant-evolve); the augment is gone next run.

## Notes
6 effects only; guardrails per 데모 밸런스 v1; unreal-mcp per D-0016.
