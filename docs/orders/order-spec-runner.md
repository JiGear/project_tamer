# Codex Order — Asset Spec Runner (명세서 기반 에셋 파이프라인)

Dispatch: `gpt-5.6-terra`, effort `medium` (escalate to `gpt-5.6-sol, high` if it
struggles), `--write`, `--cwd` = repo root (`C:\develop\project_Tamer`).

## Goal
A resumable, stage-based **asset pipeline runner** at `tools/asset-pipeline/`.
The owner writes one **spec file per asset**; the runner drives the asset through
stages, **auto-running the automatable ones and pausing at manual checkpoints**
(image generation in Midjourney is manual by choice; final approval is manual).
It **reuses** the existing `tools/asset-gen/gen.mjs` only for the Tripo 3D call.
Midjourney is the sole image-generation path.

## Reuse & runtimes
- Orchestrator = **Node.js ESM** (`.mjs`), consistent with `tools/asset-gen/`.
- Blender and Unreal stages are **Python scripts** invoked as child processes
  (those apps embed Python). The Node runner spawns them.
- **Zero npm dependencies** for the Node core (built-in `fetch`, `fs`, `child_process`).
  Spec/config files are **JSON** (no YAML dependency).

## Pipeline stages (order + auto/manual)
| # | stage | mode | does |
|---|---|---|---|
| 1 | `prompt` | AUTO | Compose the Midjourney prompt from the spec + `style.config.json` (same rules as `tools/mj-prompt-builder`). Write it to `assets/<ID>/prompt.txt`; mark state `awaiting-image`. |
| 2 | `image` | MANUAL | Owner generates in MJ, drops the chosen PNG at `assets/<ID>/concept.png`. Runner detects the file to proceed. |
| 3 | `gate1` | AUTO+confirm | On `concept.png`: (a) **palette check** — sample dominant colors, compare to the bible palette, report nearest/off colors; (b) **silhouette test** — threshold to solid black on white, save `silhouette.png` for a human glance. Emit a PASS/WARN report; require an explicit confirm to continue. |
| 4 | `tripo` | MANUAL 승인 | Stop at `awaiting-tripo-approval`; do not read a key or send a request until the owner reruns with `--approve-tripo`. |
| 5 | `model3d` | AUTO | Call Tripo image-to-3D via `asset-gen` (`node ../asset-gen/gen.mjs model ...`) → `assets/<ID>/model.glb`. |
| 6 | `cleanup` | AUTO | Run `blender/cleanup.py` headless: decimate to target tri budget, apply scale/rotation, center, export `model_clean.fbx`. |
| 7 | `rig` | SEMI | Attempt auto-rig if configured (AccuRIG/Meshy/Tripo-rig); else write a clear "manual rig needed" note. Output `model_rigged.fbx` when available. |
| 8 | `import` | AUTO | Run `ue/import_asset.py` via the UE editor Python (`-run=pythonscript` / commandlet): import the FBX into `/Game/Tamer/Art/Creatures/<ID>/`, create a Material Instance of the shared unified cel material, set the team-color param from the spec. |
| 9 | `approve` | MANUAL | Owner checks in-viewport/PIE and marks approved. |

Each stage updates the tracker and the per-asset state. Stages are **idempotent
and resumable**.

## Files to create
1. `tools/asset-pipeline/runner.mjs` — CLI:
   - `run <specfile> [--from <stage>] [--to <stage>] [--approve-tripo]` — runs stages
     in order from current state; stops at the first manual checkpoint or `--to`.
   - `status [<ID>]` — print each asset's current stage from state files.
   - `list` — list specs found.
   - On a manual checkpoint, print exactly what the human must do and the file path
     to produce, then exit 0 (re-running resumes).
2. `tools/asset-pipeline/style.config.json` — **single source of truth** mirroring
   `tools/mj-prompt-builder`: `masterSuffix`, `td` tokens, `palette` (name→hex),
   `teamColors` (ally/enemy/boss), `categories` (per-category subj/silhouette/
   marking/ar/td defaults), and a `sref` field (owner's locked code). The prompt
   stage composes from this so the runner and the HTML builder agree.
3. `tools/asset-pipeline/runner.config.example.json` — external tool paths the
   owner fills: `blenderExe`, `ueEditorExe`, `uproject` (path to `Unreal/Unreal.uproject`),
   `unifiedMaterial` (`/Game/...` path), `triTarget`, `autoRig` (off by default).
   Copy to `runner.config.json` (gitignored).
4. `tools/asset-pipeline/stages/*.mjs` — one module per stage (prompt, gate,
   model3d, cleanup, rig, import) with a common `run(ctx)` signature. Keep the
   runner thin.
5. `tools/asset-pipeline/blender/cleanup.py` — headless Blender: import glb,
   decimate to `triTarget`, apply transforms, export fbx. Read in/out paths from
   argv.
6. `tools/asset-pipeline/ue/import_asset.py` — UE Python: import fbx to the target
   content path, make the material instance, set team color, save.
7. `tools/asset-pipeline/specs/PET-01.json` — a filled example spec (tank pet).
8. `tools/asset-pipeline/README.md` — Korean: what each stage does, which are
   AUTO vs MANUAL, how to fill `runner.config.json`, and the full run loop
(write spec → run → drop MJ image → run → confirm gate → approve Tripo → auto to UE → approve).
9. Update root `.gitignore`: `tools/asset-pipeline/assets/`,
   `tools/asset-pipeline/runner.config.json`.

## Spec schema (JSON, per asset)
```
{
  "id": "PET-01",
  "category": "pet",                 // key into style.config categories
  "team": "ally",                    // ally | enemy | boss
  "features": "stone shoulder plates, short sturdy legs, big gentle eyes",
  "proportion": "2.5-3 heads",
  "negatives": "blurry, extra limbs, realistic, cluttered background",
  "threeD": { "enabled": true, "tripo": { "texture": true } },
  "acceptance": ["palette ok", "silhouette readable", "proportion ok"]
}
```
The prompt stage builds: `[category.subj + features] , [team marking] ,
[category.silhouette] , [td tokens if enabled] , [masterSuffix] --ar <ar>
--sref <sref> --sw 100 --no <negatives>`.

## State, tracker, resume
- `tools/asset-pipeline/assets/<ID>/state.json` — `{stage, done:[...], updatedAt}`.
- `tools/asset-pipeline/assets/tracker.json` + generated `tracker.md` (table:
  ID·category·team·stage·updated). Updated after every stage.
- Re-running `run` continues from the recorded stage; completed stages are skipped
  unless `--from` forces a redo.

## Hard constraints (REQUIRED)
- **Do NOT run the tool, Blender, UE, or any network call** — the Codex sandbox
  blocks network and process spawn. Author files only. The main session/owner
  smoke-tests. Where you would call an external exe, write the code path and a
  clear TODO/log if the config path is missing — never execute it.
- Zero npm deps in Node core. JSON configs. Secrets/keys are NOT handled here —
  the Tripo/image keys live in `tools/asset-gen/.env` (already built); the runner
  shells out to `asset-gen`.
- Windows write-bug clause: if your editor tool fails with "Failed to write
  file", write via PowerShell `Set-Content -LiteralPath <path> -Value @'...'@`
  (single-quoted here-string, closing `'@` at column 0). Report files written.
- Keep model/endpoint/tool specifics in named constants/config so they are easy
  to correct later.

## Gate (main session, out-of-sandbox — NOT you)
Runnable without network/Blender/UE:
`node tools/asset-pipeline/runner.mjs run tools/asset-pipeline/specs/PET-01.json --to prompt`
→ exit 0; prints a valid MJ prompt; creates `assets/PET-01/prompt.txt` and
`state.json` with stage `awaiting-image`. Also `node ... runner.mjs status` works.

## Report
List every file created/modified (`git status --porcelain`), the stage module
interface, the spec + style.config schemas as implemented, the exact external
commands (Blender/UE) the runner will invoke, and every path/field the owner must
fill in `runner.config.json` before real runs.
