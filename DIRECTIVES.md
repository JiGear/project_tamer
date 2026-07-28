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

## TD-002 — Focus on resource automation until the owner changes location
- issued: 2026-07-26
- scope: pause Unreal Editor, Blueprint, PIE, and editor-asset work; continue only resource-pipeline implementation, offline QA, documentation, and approval-gate preparation
- expires: condition: owner states that they have moved to a location where Unreal work can resume
- on-expiry: restore the recorded milestone cursor and resume Unreal work only under the normal lifecycle gates
