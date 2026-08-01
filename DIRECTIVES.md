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

## TD-005 — Continue automatic work while owner cannot run PIE QA
- issued: 2026-08-01
- scope: current M5 execution session; collect every owner-only Unreal Editor/PIE/game-feel verification as a deferred QA checklist, continue all independent supported Unreal MCP authoring and documentation, and interrupt only for a genuinely material product decision
- expires: this session (2026-08-01), unless the owner supplies a different lifetime in response to the pending TTL question
- on-expiry: revert to D-0012 verification-sized owner PIE handoffs; remove this entry and append a retirement note to `DECISIONS.md`
