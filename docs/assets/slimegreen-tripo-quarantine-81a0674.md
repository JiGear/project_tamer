# SlimeGreen Tripo candidate quarantine — `81a0674`

## Disposition

Base `81a06744f810c2b3be83133d9d06fd0a4c4a2acf` committed SlimeGreen product packages without the T01 source-of-record. This successor removes those packages and the unbound input image. They are not approved assets, must not be restored from `81a0674`, and must not be used as vendor/source reliance.

## Candidate-specific provenance review

| Required field | Evidence at `81a0674` | Decision |
|---|---|---|
| Tripo task ID or Studio/download reference | absent | FAIL |
| exact prompt | absent | FAIL |
| input identity and role | input PNG existed, but no manifest ties it to a task/generation | FAIL; removed |
| generation/download timestamp and model/version | absent | FAIL |
| cost status and credits | absent | FAIL |
| license label/version/plan | absent | FAIL |
| acquisition/source URL review | absent | FAIL |
| commercial-use review | absent | FAIL; no commercial-use claim |
| source GLB and SHA-256 | source GLB absent | FAIL |
| source SHA-256 → handoff → package chain | manifest/handoff/import-source hash absent | FAIL |

The generic manifest example and offline mock are templates/tests only, not SlimeGreen evidence.

## Exact rejected-base evidence

- Input PNG: `08b0dab17ff82532f6be977af713974841738151a12dbb141e4b96185d44f65d` — `tools/asset-gen/input/MON_SlimeGreen_Example_Crop.png`.
- Blueprint: `db9fe268b9443f9b8456b55894e8984bfd3cb53d23f028a8c212f6f9f0fe5486`.
- Material: `b880b35be46da9d7dd966364ae0d45ed43a0bb732b891b106350c2446be0dd3f`.
- StaticMesh: `cd8649f1f44b2fe51551541b0069eac8f39a63cae078c7c5a781b25da7be732e`.
- Color Texture2D: `a4df5b8d43892a6c925ca942376d31d1c8ed197b672f067754f77eeff7d40f09`.
- NormalGL Texture2D: `877a10c7b846468828459e5492f6c9c257f47624f028f1ae85084665f51916fa`.
- ORM Texture2D: `41e277772e594ef004990d7dc587795b464a1a27adaa72a4e92ef3199be616a6`.
- Preview map: `f6dfaeb0681e1aac5cccedc4609a1e022f2a2a1776a70022b9874e1ce02c9829`.

These hashes identify rejected opaque binaries only; they do not prove source continuity, ownership, license, or visual fitness.

## Re-entry contract

A future SlimeGreen candidate must be newly collected with a candidate-specific manifest. Its immutable source GLB SHA-256 must bind task/download reference, exact prompt/inputs, timestamp/model, cost/credits, license label/version/plan, source URL review, and explicit commercial-use decision. `handoff.json` must preserve source-to-staging byte identity. Product adoption remains blocked until a human owner verifies Editor package load/cook, scale, bounds, pivot, Materials/Textures, collision/LOD/Nanite, silhouette, and gameplay readability.
