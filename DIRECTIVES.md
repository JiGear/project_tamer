# Temporary Directives (TTL register)

Live register of user-issued temporary directives. NOT append-only: an
entry is REMOVED when it expires (retirement gets a one-line note in
`DECISIONS.md`). Read at session start; report active entries alongside the
cursor; the orchestrator injects relevant entries into every dispatch
binding. Expiry is evaluated at session start and at cycle boundaries
(integration/cleanup) — an in-flight unit finishes under the directive it
started with. A directive never bypasses owner gates on its own and never
grants remote/CI/push/PR/tag/release/visibility/credential/destructive
authority by itself.

Entry format:

```
## TD-<nnn> — <one-line directive>
- issued: <YYYY-MM-DD>
- scope: <what it overrides/affects; which milestones/repos/stages>
- expires: <YYYY-MM-DD | end of cycle <id> | this session (<date>) | condition: <text>>
- on-expiry: revert to <recorded default>; <cleanup action if any>
```

Worked example (illustration only, not active):

```
## TD-000 — Run CI locally except critical jobs (GitHub Actions quota)
- issued: 2026-07-17
- scope: all milestones; replaces remote CI gate runs with local gates
- expires: 2026-07-31
- on-expiry: revert to the recorded CI policy; note retirement in DECISIONS.md
```

## TD-001 — Stop dependent progress at incomplete human work
- issued: 2026-07-22
- scope: this full development cycle; when required Blueprint/editor/PIE work by the owner is incomplete, stop only the dependent path and ask the owner to finish it; independent required features, documentation, and preparation may continue
- expires: end of the current full development cycle
- on-expiry: revert to the default no-mid-run-approval execution policy; remove this entry and append a retirement note to `DECISIONS.md`

## TD-003 — Defer the current team/self-target investigation until recurrence
- issued: 2026-07-29
- scope: current M4 `BTS_FindPlayer` team/self-target diagnostic only; accept the owner's current working PIE result and continue M4 without further investigation
- expires: condition: any AI again targets itself or another Actor with the same `E_TamerTeam`
- on-expiry: resume the diagnostic from the `Array Element != Controlled Pawn`, candidate-team comparison, collision, and distance filter wiring; remove this entry and append a retirement note to `DECISIONS.md`

## TD-004 — Use provisional balance values until the formal balance pass
- issued: 2026-08-02
- scope: economy prices and numeric gameplay magnitudes that are required to continue data/implementation work but do not yet have final playtest values
- expires: condition: the formal balance pass begins or the owner explicitly replaces an individual value
- on-expiry: replace provisional values with playtest-approved values; remove this entry and append a retirement note to `DECISIONS.md`

## TD-007 — Advance R1 before the remaining M5 owner PIE gate
- issued: 2026-08-06
- scope: R1 planning and local implementation may proceed before M5 B-4/B-5/C owner PIE is complete; M5 remains IN PROGRESS and its owner gates are not waived
- expires: 2026-08-07 18:00 KST
- on-expiry: revert to the recorded M5 → R1 dependency order; finish any in-flight unit under TD-007, remove this entry, and append a retirement note to `DECISIONS.md`

## TD-008 — Use a deterministic capture stub for the first R1 implementation cycle
- issued: 2026-08-06
- scope: the initial R1 vertical slice uses one fixed defeated-monster candidate with 100% capture and defers capture probability, marks, and cost-budget handling; this does not replace the final R1 capture contract
- expires: end of the current initial R1 implementation cycle
- on-expiry: revert to D-0025's full capture target (up to three unique candidates, tier chances, marks, empty-roll reward, capacity/swap, and Toto restriction); remove this entry and append a retirement note to `DECISIONS.md`
