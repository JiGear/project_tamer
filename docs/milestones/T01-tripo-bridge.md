# T01 — Tripo 수집·검증·Unreal 인계 파이프라인

- complexity: simple
- branch / exact base (binding): `main` @ `e42f2eef0bb29a38aba2423708f062052719d4b5`
- sole writer (binding): 현재 Art/Codex 세션
- authority source (binding): 2026-08-13 사용자 직접 지시

## Objective

Tripo Studio 수동 다운로드 또는 Tripo OpenAPI v3 결과를 저장소 내부의 동일한 계약으로 수집하고, 원본을 quarantine한 뒤 GLB 구조·예산·provenance를 자동 검사하여 byte-identical intermediate와 Unreal import staging 후보를 만든다. 실제 Tripo task 생성, 유료 credit 사용, 계정/권한 변경, 원격 작업, `.uasset` 수정은 범위 밖이다.

## Owned paths (binding)

- `tools/tripo-bridge/**`
- `tools/asset-gen/**`
- `.gitignore`
- `docs/assets/tripo-bridge.md`
- `docs/design/T01-tripo-bridge.md`
- `docs/milestones/T01-tripo-bridge.md`
- `docs/devlog/**`
- `DECISIONS.md`
- `ROADMAP.md`
- `SESSION.md`

기존 untracked `outputs/unreal-automation-transport/**`, `scripts/run-unreal-automation.ps1`, `scripts/tests/**`는 소유하지 않으며 수정하지 않는다.

## Steps

1. Tripo 공식 v3 migration/API 문서와 기존 Tripo CLI/Art runner 계약을 교차 확인한다.
2. zero-dependency Node CLI로 metadata contract, GLB 구조 검사, quarantine/intermediate/Unreal staging 승격을 구현한다.
3. 기존 Tripo API CLI를 환경변수로 지정한 local mock endpoint에서 검증 가능하게 만든다.
4. key 없는 fixture dry-run과 local mock API test를 실행한다.
5. 한국어 운영 문서와 연속성/evidence를 갱신한다.

## DoD

1. `node tools/tripo-bridge/tripo-bridge.mjs dry-run --asset-id T01_Mock` → exit `0`, `TRIPO_BRIDGE_DRY_RUN_OK`, quarantine → intermediate → Unreal staging 경로와 `/Game/Tamer/**` target 출력.
2. `node --test tools/tripo-bridge/tests/*.test.mjs tools/asset-gen/tests/*.test.mjs` → exit `0`, 모든 test pass; 외부 network/유료 API 없음.
3. `node --check tools/tripo-bridge/tripo-bridge.mjs && node --check tools/asset-gen/gen.mjs` → exit `0`.
4. `git diff --check` → exit `0`.
5. `git status --short` → T01 변경과 기존 사용자 untracked 파일이 구분되어 보임.

## Gates

- Focused: Node syntax, built-in test runner, dry-run.
- Full: 기존 `node tools/asset-pipeline/qa.mjs` 회귀.
- `[사람·Editor]`: 실제 후보를 Unreal Editor Import로 열어 scale, bounds, pivot, material, skeleton/Animation, silhouette를 확인하기 전 제품 채택 금지.

## Open questions

None. 유료 호출은 금지되어 local mock만 사용하고, 실제 후보의 license/provenance가 불완전하면 자동으로 quarantine 유지한다.

## Evidence

Tested from local `main` base/head `e42f2eef0bb29a38aba2423708f062052719d4b5` (working-tree implementation; no commit/push).

1. `node tools/tripo-bridge/tripo-bridge.mjs dry-run --asset-id T01_Mock`
   → exit `0`; `TRIPO_BRIDGE_DRY_RUN_OK`; `/Game/Tamer/Art/Tripo/T01_Mock`;
   quarantine/intermediate/staging SHA-256 all
   `7a6ccf664ea274eaf24b3b3a23f271d3b18fa0bc44c45be9154c0c67f3ac25e2`.
2. `node --test tools/tripo-bridge/tests/*.test.mjs tools/asset-gen/tests/*.test.mjs`
   → exit `0`; tests `6`, pass `6`, fail `0`. API coverage used localhost only.
3. `node --check tools/tripo-bridge/tripo-bridge.mjs && node --check tools/asset-gen/gen.mjs && node --check tools/asset-pipeline/runner.mjs`
   → exit `0`.
4. `node tools/asset-pipeline/qa.mjs`
   → exit `0`; existing prompt/image/gate/approval/resume regression passed.
5. Direct model command without `--approve-paid` → child exit `1`, paid request
   refused before key/file/network work. The shell assertion command exited `0`.
6. `git check-ignore -v <dry-run handoff>` → matched `.gitignore` line 41,
   `tools/tripo-bridge/work/`.
7. `git diff --check` → exit `0`.

No real Tripo task, paid credit, external upload, Unreal mutation, `.uasset`
write, remote change, commit, or push occurred.

## Post-commit correction — SlimeGreen at `81a0674`

The statement above is scoped to the original T01 tooling run. Exact base `81a06744f810c2b3be83133d9d06fd0a4c4a2acf` later committed seven SlimeGreen product packages and an input PNG without a source GLB, candidate manifest, handoff, task/download reference, prompt, timestamp/model, cost/credits, or reviewed license/plan. The remediation successor removes those eight files; their hashes and the provenance FAIL matrix are recorded in `docs/assets/slimegreen-tripo-quarantine-81a0674.md`. The bridge remains DONE as offline tooling, but SlimeGreen product adoption is rejected pending a new source-hashed collection and human Editor load/cook/rendered-visual review.
