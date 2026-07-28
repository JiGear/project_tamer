# Superseded — Original Asset-Gen Order

> **Do not implement this order.** On 2026-07-26 the owner selected
> Midjourney as the sole image-generation path. Gemini/OpenAI image generation
> and the `image` CLI command were removed. The current supported tool is the
> Tripo-only `model` command documented in `tools/asset-gen/README.md`, and it
> may run only after the asset runner's explicit `--approve-tripo` checkpoint.

# Original Codex Order — Asset-Gen CLI (historical)

Dispatch: `gpt-5.6-terra`, effort `medium`, `--write`, `--cwd` = repo root
(`C:\develop\project_Tamer`).

## Goal
A small **zero-dependency Node.js CLI** at `tools/asset-gen/` that an agent (or
the user) calls to generate assets on demand, so nobody touches Midjourney/Tripo
web UIs directly:
- `image` subcommand → **Gemini image API (Nano Banana)** [primary] or **OpenAI
  GPT-Image** [optional] → saves PNG(s).
- `model` subcommand → **Tripo API** image-to-3D → downloads a GLB/model.

## Hard constraints
- **ZERO npm dependencies.** Use Node's built-in global `fetch` (Node 18+) and
  `fs`. Do NOT add a dependency list requiring `npm install`. ESM (`.mjs`).
- **Do NOT run the tool or any network call** — the Codex sandbox has no network
  (`spawn`/net blocked). Only author files. The main session smoke-tests later.
- Read secrets from `tools/asset-gen/.env` (never hardcode, never print keys).
  Parse the .env yourself (simple KEY=VALUE lines) or use
  `process.loadEnvFile?.()` if available; do not add a dotenv dependency.
- Windows write-bug clause: if your editor tool fails with "Failed to write
  file", write via PowerShell `Set-Content -LiteralPath <path> -Value @'...'@`
  (single-quoted here-string, closing `'@` at column 0). Report files written.

## Files to create
1. `tools/asset-gen/gen.mjs` — CLI entry. Arg parsing (no framework). Subcommands:
   - `image --prompt "<text>" [--ref <path.png>] [--provider gemini|openai]
     [--n 1] [--model <id>] --out <path.png> [--json]`
       · gemini (default): POST `https://generativelanguage.googleapis.com/v1beta/models/${MODEL}:generateContent?key=${GEMINI_API_KEY}`.
         Body: contents[].parts with the text prompt, and if `--ref`, also an
         `inlineData` part (base64 of the ref image + its mimeType) so style/
         character is carried. Default MODEL from env `GEMINI_IMAGE_MODEL` or a
         sensible current image-capable Gemini model (make it a single const/env
         so it's easy to update). Parse response
         `candidates[0].content.parts[]`, find the part with `inlineData.data`
         (base64), decode and write to `--out`. If `--n>1`, write `out`, `out_2`, …
       · openai (optional): POST `https://api.openai.com/v1/images/generations`
         with `OPENAI_API_KEY` (model `gpt-image-1`), decode b64_json → PNG.
   - `model --image <path.png> [--texture true] [--model-version <id>] --out <path.glb> [--json]`
       · Tripo: create an image-to-3D task, then poll until done, then download.
         Auth header `Authorization: Bearer ${TRIPO_API_KEY}`. Base
         `https://api.tripo3d.ai/v2/openapi`. Typical flow: (a) upload/encode the
         image, (b) POST `/task` with `type: "image_to_model"`, (c) poll
         `GET /task/{task_id}` until `status` is success/failed, (d) download the
         result model URL (glb/pbr) to `--out`. Implement polling with a timeout
         and clear status logging. Keep endpoint/field names in named constants
         so they are easy to correct against Tripo's current docs.
   - On missing key / arg → clear error to stderr + non-zero exit. On success →
     print the absolute output path (and a JSON line if `--json`).
2. `tools/asset-gen/.env.example` — commented template:
   `GEMINI_API_KEY=`, `GEMINI_IMAGE_MODEL=` (with a default noted),
   `TRIPO_API_KEY=`, `OPENAI_API_KEY=` (optional).
3. `tools/asset-gen/README.md` — Korean quickstart: how to fill `.env`, and copy-
   paste example commands for `image` and `model`, plus the anchor-image
   (style-lock) workflow (pass the same `--ref` every time to keep tone).
4. Update root `.gitignore`: add `tools/asset-gen/.env`, `tools/asset-gen/out/`,
   and any `tools/asset-gen/node_modules/` (should not exist, but be safe).

## Design notes
- Make model IDs and API base URLs named constants at the top of `gen.mjs`
  (they change; the user/main session may need to tweak).
- Keep everything in one file where reasonable; small helper for `.env` parse and
  base64 image read/write.
- Robust errors: surface HTTP status + response body text on failure.

## Gate (main session, out-of-sandbox — NOT you)
Once the user adds real keys to `.env`:
`node tools/asset-gen/gen.mjs image --prompt "a simple test icon" --out tools/asset-gen/out/test.png`
→ exit 0, PNG file created. (You do not run this.)

## Report
List every file created/modified (`git status --porcelain`), the exact env var
names you used, the default model IDs you chose, and any Tripo endpoint/field
assumptions the user should verify against current Tripo docs.
