# S01 — Runtime systemization and demo-code removal

## Intent

Replace one-off A02 demonstration behavior with a reusable, data-driven
animation boundary without changing command, damage, party, or defeat meaning.
The same audit also records the next scalability repairs for the 1–9 party UI
and command pipeline, but S01 authors only the animation boundary.

## Evidence-backed problems

- `TamerAnimationBootstrapSubsystem` scans every `ACharacter` twice per second
  and identifies the Trainer by class-name and mesh-path strings.
- `TamerAnimationDriverComponent` polls raw Q/E/R input, reflects Blueprint
  cooldown and health properties by string, treats collision-off as death, and
  switches the mesh to `PlayAnimation` mode.
- Animation paths and the audit commandlet's asset list are hard-coded for one
  Trainer. Adding another Trainer skin or creature duplicates native code.
- `BP_Trainer` contains repeated key 1–9 selection branches, duplicated skill
  cooldown state, and long cross-graph wires. Those are later slices because
  they share one human-authored Blueprint and must be refactored sequentially.

## Architecture

1. `UTamerAnimationProfile` is a reusable `UPrimaryDataAsset` containing soft
   references for locomotion and one-shot animation resources plus slot/blend
   configuration.
2. `UTamerAnimationDriverComponent` is event-driven. It exposes explicit
   `PlayCommand`, `PlaySkill1`, `PlaySkill2`, `PlayHit`, and `PlayDeath` calls,
   plays one-shots through the current AnimInstance slot, and never owns input,
   health, collision, command acceptance, locomotion, or global discovery.
3. `UTamerAnimationBootstrapSubsystem` remains an explicit idempotent
   `EnsureAnimationDriver(Owner, Profile)` helper. It never ticks or scans.
4. Editor auditing is read-only and parameter-driven in `TamerEditor`. It
   recursively consumes an explicit `/Game` root instead of a Trainer-only
   array. Destructive repair behavior is intentionally not part of the audit.
5. Locomotion and jump remain AnimBlueprint responsibilities. The profile
   provides their resources; it does not make the runtime component poll
   velocity or falling state.

## Next systemization queue

1. Party selection: one `TrySelectPartyIndex(Index)` path for keys 1–9, one
   explicit select-all path, and paging independent from selection.
2. Skill presentation: replace duplicated Skill 1/2 cooldown variables with a
   slot record/array while preserving the current two-slot UI.
3. HUD roster: render occupied members from the party model instead of nine
   manually wired branches; hard cap 9 and unlocked summed-cost capacity remain
   separate per D-0021.
4. Commands: adopt C05's canonical command event after its owner Enum/Struct
   schema gate; do not create a competing temporary event.
5. R1: retire the TD-008 fixed `MON_01` capture stub only at its directive
   boundary; do not mix the stub and final probability system.

## Non-goals

- No Blueprint graph rewiring or asset creation in S01.
- No change to Q/E/R, cooldown, damage, defeat, or party contracts.
- No automatic world scan, class-name matching, property reflection, or raw
  input polling as a compatibility fallback.
- No node-overlap cleanup by moving behavior blindly; D-0028 requires later
  function-level graph decomposition and non-overlapping layout.
