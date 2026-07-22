# M4 — Enemy Variants, Boss, and Waves

## Objective

Reuse the learned BT architecture for melee and ranged enemies, a phased boss,
and a data-driven arena wave sequence.

## Owned paths

- `Unreal/Content/Tamer/AI/**`
- `Unreal/Content/Tamer/Combat/**`
- `Unreal/Content/Tamer/Enemies/**`
- `Unreal/Content/Tamer/Waves/**`
- `Unreal/Content/Tamer/UI/**`
- `Unreal/Content/Tamer/Maps/**`

## Steps

1. Derive melee and ranged variants from shared Blueprint parents.
2. Add a ranged-position/attack BT branch.
3. Add boss phase state and phase-specific BT branches.
4. Create wave data, spawn points, progression, victory, and defeat events.

## Definition of Done

- `[human·PIE]` Run a mixed wave. Expected: melee closes distance while ranged
  enemies maintain a usable firing position.
- `[human·PIE]` Reduce boss health below its threshold. Expected: phase state
  changes once and the BT selects the phase-two pattern.
- `[human·PIE]` Clear all configured waves. Expected: each wave advances once
  and the final clear produces victory.
- `[human·PIE]` Kill the trainer. Expected: spawning stops and defeat occurs.

## Evidence

Pending M3.
