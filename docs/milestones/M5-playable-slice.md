# M5 — Playable Slice Polish

## Objective

Turn the learning lab into a readable prototype with UI, feedback, tuned combat,
camera behavior, restart flow, and a complete short session.

## Owned paths

- `Unreal/Content/Tamer/**`
- `Unreal/Config/**`

## Steps

1. Add health, command, wave, boss, victory, and defeat UI.
2. Add placeholder hit, death, revive, and command feedback.
3. Tune camera, movement, AI spacing, damage, cooldowns, and wave pacing.
4. Add restart and replay flow.

## Definition of Done

- `[human·PIE]` Start from the lab entry and play through victory. Expected: a
  complete session requires no editor intervention.
- `[human·PIE]` Replay and intentionally lose. Expected: defeat UI appears and
  restart begins a clean new session.
- `[human·PIE]` Observe commands and combat. Expected: targets, damage, party
  state, and wave state are readable without opening Blueprint debug windows.
- `git status --short -- Unreal/Content/Tamer Unreal/Config` from repository root.
  Expected: only intended project assets/configuration are listed.

## Evidence

Pending M4.
