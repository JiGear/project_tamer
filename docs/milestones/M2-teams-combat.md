# M2 — Teams and Combat Loop

## Objective

Extend the learned BT into allied and hostile roles using Blueprint interfaces,
actor components, AI Perception, health, attack range, and hit/death events.

## Owned paths

- `Unreal/Content/Tamer/AI/**`
- `Unreal/Content/Tamer/Combat/**`
- `Unreal/Content/Tamer/Characters/**`
- `Unreal/Content/Tamer/Maps/**`

## Steps

1. Add Blueprint team data and target filtering.
2. Add `BPI_Damageable` and `BPC_Health`.
3. Add Chase/Attack branches with observer aborts.
4. Add Blueprint attack task and cooldown decorator.
5. Validate ally-versus-hostile targeting in the AI debugger.

## Definition of Done

- `[human·PIE]` Place one ally and one hostile. Expected: each ignores its own
  team and selects the opposing team.
- `[human·PIE]` Allow combat to run. Expected: chase transitions to attack in
  range, health falls, and death fires once.
- `[human·PIE]` Inspect both AIs with the AI debugger. Expected: target keys and
  observer-abort transitions match visible behavior without runtime errors.

## Evidence

- 2026-07-22 owner-authored foundation assets verified on disk:
  `E_TamerTeam`, `BPI_TeamAgent`, `BPI_Damageable`, `BPC_Health`,
  `BTT_AttackTarget`, and `BP_TamerGameMode`.
- These assets are preparation only. Team filtering, chase/attack transition,
  health/death behavior, and debugger checks have not been accepted through
  the M2 human PIE checklist; M1 remains a dependency.
