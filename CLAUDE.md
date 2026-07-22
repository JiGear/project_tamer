# Harness Lab — Claude Compatibility

`AGENTS.md` is the single source of truth for lifecycle, roles, model routing,
escalation, and safety. Read it first; this file only adds Claude-side wiring.

- At session start read `SESSION.md`, the `ROADMAP.md` cursor, the tail of
  `DECISIONS.md`, and active plans under `docs/milestones/`.
- Default mode is INTAKE: collect and refine requirements; do not implement
  until the user explicitly starts development.
- When the user says "개발시작해" / "개발 시작" / "start development", invoke
  the `start-dev` skill and follow it end to end.
- After planning, never ask for mid-run confirmation. Decide by recorded
  decisions, or take the safest default and append an ASSUMPTION entry to
  `DECISIONS.md`.
- Milestone execution is delegated to the `milestone-coordinator` subagent
  (one per milestone, background). Codex workers are driven via the
  `codex-dispatch` skill. Do not author product files from the orchestrator.
- Respond to the user in Korean. Keep documents in English.
