# M5 Deferred PIE QA — 2026-08-01

Owner is away from the Unreal Editor during this execution window. The items
below are intentionally deferred; MCP compile/save evidence is not treated as
runtime or game-feel evidence.

> Current owner execution document: [`away-qa-2026-08-02.md`](away-qa-2026-08-02.md).
> This file is retained as historical deferred-QA evidence; items explicitly
> marked passed or superseded below are not a next gate.

## Skill cooldowns

- `[통과 2026-08-02] [사람·PIE] Skill 1 regression`: LMB starts a 5-second cooldown only when the
  remaining value is `<= 0`, drains to zero, updates the HUD, and cannot be
  reset by repeated LMB while cooling. (Previously owner-verified; recheck only
  because the shared Tick chain now also updates Skill 2.)
- `[사람·PIE] Skill 2`: RMB starts an 8-second cooldown only when remaining is
  `<= 0`, drains to zero, updates the second HUD bar, and cannot be reset by
  repeated RMB while cooling.

## Boss HUD

- `[통과 2026-08-02] [사람·PIE] Phase source`: during the Wave 3 boss fight, the boss panel is
  visible, HP decreases continuously, and the phase label reads `PhaseOne`
  before the 50% transition and `PhaseTwo` after it. Confirm it no longer shows
  the previous hard-coded `ACTIVE` text.
- `[통과 2026-08-02] [사람·PIE] Boss lifecycle`: the boss panel does not appear for non-boss
  waves and is hidden or otherwise no longer active after the boss dies.

## Party selection and HUD

- `[사람·PIE] Direct selection regression`: keys `1` through `9` move the
  selected-slot highlight to the corresponding occupied live-roster index.
  Every key is guarded by `PartyMembers IsValidIndex`; with the normal
  three-member/default-capacity roster, first select member 1–3 and then press
  keys `4`–`9`.
  The previous valid selection must remain unchanged and no empty slot may
  become the effective selected member.
- `[대체됨] Tab selection cycle`: this old criterion is invalidated by D-0022.
  `Tab` must page a maximum-five-row party HUD between slots 1–5 and 6–9
  without changing the selected party member.
- `[사람·PIE] Capacity presentation`: the default unlocked cost capacity is 3;
  slots 4–9 are locked/unused and cannot be selected. After the future R2
  currency upgrades, slots unlock progressively up to 9. Nine 1-cost members
  can fill all slots at capacity 9, while higher-cost combinations are limited
  by their summed cost (D-0021).
- `[사람·PIE] Down/revive regression`: the downed member dims and returns to
  the normal live presentation after revive without duplicating the roster.

## Shell, match flow, and environment

- `[사람·PIE] Full path`: `L_TamerEntry` -> loading/press-any-key -> main menu
  -> `GAME START` -> `L_TamerLab` works with menu cursor/UI input and combat
  game input in the correct screens.
  Static graph search did not find explicit `Input Mode` or cursor nodes in
  the entry EventGraphs, so confirm mouse cursor/click behavior on the entry
  screens and restored game input after travel rather than inferring it from
  the asset defaults.
- `[통과 2026-08-02] [사람·PIE] Terminal flow`: Victory and Defeat stop further progression;
  Enter restart remains clean and produces no Blueprint runtime errors.
- `[사람·PIE] Navigation`: press `P` in `L_TamerLab` and confirm green NavMesh
  coverage includes the player, all four wave spawn points, and the combat
  floor.
- `[사람·PIE] Game feel`: review cooldown durations, ranged spacing, wave
  delays, hit/down/revive readability, and boss-phase readability together.

## Log evidence to capture later

- Screenshot of Skill 2 full/partially drained/empty cooldown states.
- Screenshot of the boss HUD before and after the PhaseTwo transition.
- Screenshot of party selection on the highest occupied slot and both `Tab`
  HUD pages, confirming the selected member is unchanged by paging.
- Output Log segment from entry through Victory or Defeat with no
  `Blueprint Runtime Error`, `Accessed None`, or compiler error.
