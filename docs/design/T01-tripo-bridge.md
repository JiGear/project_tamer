# T01 Tripo Bridge 설계

## 방향

기존 `tools/asset-gen`은 Tripo 요청/다운로드 adapter로 유지하고, 새 `tools/tripo-bridge`가 source of record와 Unreal handoff를 소유한다. 두 진입점은 다음에 합류한다.

- Tripo Studio/manual download: 사용자가 GLB와 provenance manifest를 `collect`에 전달
- Tripo OpenAPI: API adapter가 다운로드한 GLB와 task metadata를 같은 `collect`에 전달

`collect`는 원본을 수정하지 않는다. SHA-256으로 식별한 quarantine copy를 만든 뒤 GLB JSON/BIN chunk를 읽어 structural facts를 검사하고, 통과 시 byte-identical intermediate와 import staging copy를 만든다. staging은 `.uasset`이 아니며 Unreal Editor가 나중에 import할 외부 파일이다.

## 경로 계약

기본 runtime root는 Git에서 무시되는 `tools/tripo-bridge/work/`이다.

```text
work/
  quarantine/<asset-id>/<source-sha256>/source.glb
  quarantine/<asset-id>/<source-sha256>/metadata.json
  intermediate/<asset-id>/<source-sha256>/<unreal-asset-name>.glb
  unreal-staging/<asset-id>/<source-sha256>/<unreal-asset-name>.glb
  unreal-staging/<asset-id>/<source-sha256>/handoff.json
```

`handoff.json`의 `unreal.destination`은 반드시 `/Game/Tamer/**`이고, filesystem product path를 직접 쓰지 않는다.

## Metadata contract

입력 manifest는 `schema_version`, `asset_id`, `display_name`, `source`, `provenance`, `license`, `intended_unreal`, `technical_budget`을 가진다. 필수 채택 gate:

- `source.provider = tripo`
- Tripo `task_id` 또는 Studio download reference
- prompt/input reference와 생성/다운로드 timestamp
- license label/source URL 및 commercial-use 검토 상태
- 비용 상태(`none`, `unknown`, `paid`)와 실제/예상 credit
- Unreal asset name/prefix, `/Game/Tamer/**` destination, static/skeletal intent
- max triangles/materials/textures, target height와 허용 오차

license URL/검토가 없으면 기술 검사가 통과해도 `quarantine`이며 staging을 만들지 않는다.

## 자동 검사와 사람 gate

자동 검사:

- GLB magic/version/declared length/chunk bounds
- JSON parse, scene/mesh/primitive/accessor/material/image/texture/skin/animation count
- triangle 추정치(인덱스 accessor 또는 POSITION count 기준)
- configured budget
- path/naming/provenance/license contract
- quarantine/intermediate/staging hash 동일성

사람 Editor/PIE:

- visual silhouette, target scale/bounds, pivot/ground contact
- material channel correctness와 texture color space
- skeletal hierarchy/weights/Animation quality
- collision, LOD/Nanite, gameplay readability
- 최종 `/Game/Tamer/**` 위치 채택

## Tripo API contract

공식 migration 문서의 current v3 adapter:

- base: `https://openapi.tripo3d.ai/v3`
- upload: `POST /files`
- image-to-model: `POST /generation/image-to-model`
- task poll: `GET /tasks/{task_id}`
- auth: `Authorization: Bearer $TRIPO_API_KEY`

base URL은 `TRIPO_API_BASE`로 override 가능하게 하여 localhost mock에서 유료 호출 없이 검증한다. 실제 task 생성은 기존 runner의 `--approve-tripo` owner gate 뒤에서만 허용한다.
