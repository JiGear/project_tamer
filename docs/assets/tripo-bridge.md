# Project Tamer Tripo Bridge 사용법

이 도구는 Tripo에서 받은 3D 자산을 바로 제품에 넣지 않고 다음 단계로 분리합니다.

`Tripo 생성/다운로드 → quarantine 원본 → 검증된 intermediate → Unreal import staging → 사람 Editor 검토 → /Game/Tamer/**`

`.uasset`을 만들거나 수정하지 않으며, 기본 작업 폴더 `tools/tripo-bridge/work/`는 Git에서 무시됩니다.

## 1. 키와 유료 호출

- 실제 API key는 환경변수 `TRIPO_API_KEY` 또는 무시되는 `tools/asset-gen/Tripo.env`만 사용합니다.
- API base override는 local mock test용 `TRIPO_API_BASE`입니다. 기본값은 공식 v3 `https://openapi.tripo3d.ai/v3`입니다.
- 직접 API CLI는 `--approve-paid` 없이는 task를 만들지 않습니다.
- 통합 runner는 기존 `--approve-tripo` gate 뒤에서만 `--approve-paid`를 내부 전달합니다.
- 이 파이프라인 구축/테스트에서는 실제 Tripo endpoint나 credit을 사용하지 않습니다.

## 2. 키 없는 dry-run

```powershell
node tools/tripo-bridge/tripo-bridge.mjs dry-run --asset-id T01_Mock
```

기대 결과는 `TRIPO_BRIDGE_DRY_RUN_OK`와 다음 4개 경로입니다.

- `quarantine/.../source.glb`: 다운로드 원본 byte copy
- `intermediate/.../SM_T01_Mock.glb`: 기술/라이선스 gate를 통과한 재현 가능한 중간본
- `unreal-staging/.../SM_T01_Mock.glb`: Unreal Editor Import 입력
- `unreal-staging/.../handoff.json`: `/Game/Tamer/**` 목적지와 검사/사람 gate

## 3. Tripo Studio에서 수동 다운로드한 GLB 수집

1. `manifest.example.json`을 작업 폴더 밖 또는 무시된 로컬 폴더에 복사합니다.
2. `task_id` 또는 `studio_download_reference`, prompt, input reference, 생성 시각, model version, 비용, license를 기록합니다.
3. `intended_unreal.destination`은 반드시 `/Game/Tamer/**`로 지정합니다.
4. 먼저 읽기 전용 검사를 합니다.

```powershell
node tools/tripo-bridge/tripo-bridge.mjs validate `
  --manifest C:\path\MON_MossSnail.json `
  --source C:\Downloads\MON_MossSnail.glb
```

5. 통과 후보를 수집합니다.

```powershell
node tools/tripo-bridge/tripo-bridge.mjs collect `
  --manifest C:\path\MON_MossSnail.json `
  --source C:\Downloads\MON_MossSnail.glb
```

license `source_url`과 `commercial_use_reviewed=true`가 없으면 기술 검사가 통과해도 quarantine만 생성됩니다.

## 4. API adapter

공식 v3 흐름은 `POST /files` → `POST /generation/image-to-model` → `GET /tasks/{task_id}` → 만료 전 model URL 다운로드입니다.

```powershell
$env:TRIPO_API_KEY = '<local secret>'
node tools/asset-gen/gen.mjs model `
  --image C:\path\concept.png `
  --texture true `
  --out tools\asset-pipeline\assets\MON-01\model.glb `
  --approve-paid
```

실제 유료 호출은 소유자가 credit/입력을 확인한 경우에만 실행합니다. 다운로드 뒤에는 별도의 manifest를 작성하고 Tripo Bridge `collect`를 실행해야 provenance/handoff가 완성됩니다.

## 5. Metadata 계약

필수 필드:

- `schema_version: 1`
- `asset_id`, `display_name`
- `source.provider: tripo`, `task_id` 또는 `studio_download_reference`, `generated_at`, `model_version`
- `provenance.prompt`, `input_references`, `cost_status`, `credits`
- `license.label`, `source_url`, `commercial_use_reviewed`, `notes`
- `intended_unreal.asset_name`, `/Game/Tamer/**` destination, `static_mesh|skeletal_mesh`
- `technical_budget.max_triangles|max_materials|max_textures`, 선택적 target height/tolerance

`handoff.json`에는 source/manifest SHA-256, GLB structure facts, budget 결과, staging 경로, Unreal 목적지, 미완료 사람 gate가 기록됩니다.

## 6. 자동 검사와 Unreal 인계

자동:

- GLB v2 magic/version/chunk/JSON/accessor 구조
- mesh/primitive/triangle/material/texture/image/skin/Animation count
- POSITION bounds 기반 크기(제공되는 경우)
- Static/Skeletal intent와 skin 존재 일치
- naming과 `/Game/Tamer/**` 경로
- source/intermediate/staging byte-identical SHA-256
- provenance/license/cost metadata

사람 Editor 검증 전에는 채택하지 않습니다.

- Import scale, bounds, pivot, ground contact
- material channel과 Texture color space
- Skeleton, skin weights, Animation/retarget
- collision, LOD/Nanite와 성능
- silhouette와 gameplay readability
- 최종 Content Browser 경로

## 7. 로컬 검증

```powershell
node --check tools/tripo-bridge/tripo-bridge.mjs
node --check tools/asset-gen/gen.mjs
node --test tools/tripo-bridge/tests/*.test.mjs tools/asset-gen/tests/*.test.mjs
node tools/asset-pipeline/qa.mjs
```

mock test는 localhost만 사용하며 외부 Tripo 호출이나 credit 사용이 없습니다.

## 공식 원문 기준

- v3 migration: https://developers.tripo3d.ai/en/docs/migration-v2-to-v3
- 현재 공개 API docs: https://docs.tripo3d.ai/get-started/introduction.html
- task result URL은 문서상 기본 5분 만료이므로 API adapter는 완료 즉시 다운로드합니다.
- 공식 Python SDK `tripo3d`도 제공되지만 이 저장소는 기존 zero-dependency Node adapter를 유지합니다.
