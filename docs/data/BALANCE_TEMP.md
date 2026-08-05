# Temporary Balance Values

Status: provisional under D-0024. Replace during the formal balance pass.

The source-of-truth number is `DT_Relic.Value`. Ratio values use `0.10 = 10%`.
Integer values represent a count or threshold delta. Blueprint consumers must
read this value instead of duplicating the number as a literal.

| Effect | Value | Interpretation |
|---|---:|---|
| `OnKillPartyHeal` | 0.05 | 처치 시 파티원 최대 체력의 5% 회복 |
| `BattleStartShield` | 0.10 | 전투 시작 시 최대 체력의 10% 보호막 |
| `CritChanceUp` | 0.05 | 치명타 확률 +5%p |
| `MeleeAttackUp` | 0.10 | 근접 공격 피해 +10% |
| `EssenceGainUp` | 0.15 | 정수 획득량 +15% |
| `ClearGoldUp` | 0.15 | 전투 클리어 골드 +15% |
| `GoldToAttack` | 0.01 | 보유 골드 100당 공격력 +1% |
| `ShopDiscount` | 0.10 | 상점 가격 -10% |
| `CaptureChanceUp` | 0.10 | 포획 확률 +10%p |
| `StartMark` | 1 | 원정 시작 시 마크 +1 |
| `CaptureCandidatePlus1` | 1 | 포획 후보 수 +1 |
| `XPGainUp` | 0.15 | 진화 XP 획득량 +15% |
| `EvoXPHalf` | 0.50 | 필요 진화 XP를 기존의 50%로 변경 |
| `SynergyThresholdMinus1` | 1 | 선택 시너지 임계치 -1 |
| `CostBudgetPlus1` | 1 | 파티 코스트 용량 +1, 하드 캡 9 유지 |
| `FormlessThresholdMinus1` | 1 | 무형 시너지 임계치 -1 |
| `PartyRegen` | 0.01 | 초당 최대 체력의 1% 회복 |
| `RetreatEssenceKeep` | 0.50 | 후퇴 시 획득 정수의 50% 보존 |
| `RestHealUp` | 0.25 | 휴식 회복량 +25% |

## Weapon economy defaults

- `WPN_Dagger`: `UnlockCost=0` — fixed demo starting weapon.
- `WPN_Slingshot`: `UnlockCost=150` — provisional later unlock.
- Other weapon costs remain provisional as listed in `DT_Weapon.csv`.

## Party-cost upgrade defaults

The permanent contract remains default 3 and hard cap 9 (D-0021). Six
`MaxCostBudget +1` upgrades use provisional costs `150 / 300 / 500 / 750 /
1050 / 1400`. The formal economy pass may change prices, but must keep the
six-step total unless the owner changes D-0021.
