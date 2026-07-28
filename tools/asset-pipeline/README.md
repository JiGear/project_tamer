# 에셋 파이프라인 러너

자산 하나당 JSON 명세 하나를 작성하고, 자동 단계는 실행하며 사람의 판단이 필요한 지점에서는 안전하게 멈추는 재개형 로컬 파이프라인입니다. Node.js 18+만 필요하며 Node 코어에는 npm 의존성이 없습니다. Tripo/API 생성은 기존 `tools/asset-gen/gen.mjs`를 그대로 호출합니다.

## 준비

`runner.config.example.json`을 `runner.config.json`으로 복사하고 다음 값을 실제 PC 경로/프로젝트에 맞게 채웁니다. 이 파일과 생성 산출물은 Git에서 무시됩니다.

| 필드 | 입력할 값 |
| --- | --- |
| `blenderExe` | `blender.exe` 절대 경로 |
| `ueEditorExe` | `UnrealEditor-Cmd.exe` 절대 경로 |
| `uproject` | `Unreal/Unreal.uproject` 절대 경로 |
| `unifiedMaterial` | 공유 cel material 또는 parent material의 `/Game/...` 경로 |
| `triTarget` | 목표 삼각형 수 |
| `autoRig` | 기본값 `off`; 자동 리그를 쓸 경우 `provider`, 실행 파일 `command`, 그리고 `{input}`/`{output}` 자리표시자를 쓰는 `args`를 입력 |

또한 `style.config.json`의 `sref`를 소유자가 잠근 Midjourney 스타일 코드로 바꾸세요. 비어 있으면 `--sref`를 붙이지 않으므로, 앵커 이미지를 고르기 전에도 유효한 프롬프트를 만들 수 있습니다. 이 파일은 프롬프트 빌더와 같은 마스터 문구, 3D 토큰, 팔레트, 팀색, 카테고리 규칙의 단일 소스입니다.

## 단계

| 단계 | 모드 | 결과 |
| --- | --- | --- |
| `prompt` | AUTO | `prompt.txt` 생성 후 이미지 대기 |
| `image` | MANUAL | MJ 선택본 `concept.png` 대기. 다른 이미지 API는 사용하지 않음 |
| `gate1` | AUTO + 확인 | 팔레트 보고서와 `silhouette.png` 생성, `--confirm gate1` 필요 |
| `tripo` | MANUAL 승인 | 비용·컨셉을 다시 확인. `--approve-tripo` 전에는 키를 읽거나 요청을 보내지 않음 |
| `model3d` | AUTO | Tripo 승인 뒤 `asset-gen model`로 `model.glb` 생성 |
| `cleanup` | AUTO | Blender가 감면·변환·중심 정렬 후 `model_clean.fbx` 생성 |
| `rig` | SEMI | 기본은 수동 리그 안내 후 `model_rigged.fbx` 대기 |
| `import` | AUTO | UE에 `/Game/Tamer/Art/Creatures/<ID>/`로 import 및 Material Instance 생성 |
| `approve` | MANUAL | viewport/PIE 확인 뒤 `--approve` |

## 전체 실행 루프

```powershell
# 1. 명세 작성 또는 예제 사용. prompt까지만 생성한다.
node tools/asset-pipeline/runner.mjs run tools/asset-pipeline/specs/PET-01.json --to prompt

# 2. prompt.txt를 Midjourney에 넣고 선택한 PNG를 아래 위치에 둔다.
# tools/asset-pipeline/assets/PET-01/concept.png

# 3. 게이트를 실행한다. 실루엣을 확인하고 명시적으로 승인한다.
node tools/asset-pipeline/runner.mjs run tools/asset-pipeline/specs/PET-01.json
node tools/asset-pipeline/runner.mjs run tools/asset-pipeline/specs/PET-01.json --confirm gate1

# 4. Tripo 크레딧 사용을 명시적으로 승인한 뒤에만 3D 생성으로 진행한다.
node tools/asset-pipeline/runner.mjs run tools/asset-pipeline/specs/PET-01.json --approve-tripo

# 5. 기본 리그 설정에서는 runner가 멈춘다. 리그 FBX를 만든 뒤 다시 실행한다.
# tools/asset-pipeline/assets/PET-01/model_rigged.fbx
node tools/asset-pipeline/runner.mjs run tools/asset-pipeline/specs/PET-01.json

# 6. UE viewport/PIE 확인 후 최종 상태를 승인한다.
node tools/asset-pipeline/runner.mjs run tools/asset-pipeline/specs/PET-01.json --approve
```


상태는 `assets/<ID>/state.json`에, 전체 표는 `assets/tracker.json`과 `assets/tracker.md`에 기록됩니다. `status [ID]`, `list`, `--from <stage>`, `--to <stage>`를 사용할 수 있고, 완료된 단계는 `--from`을 주지 않는 한 건너뜁니다.

## 오프라인 QA

외부 키·Blender·Unreal 없이 prompt, 수동 image 대기, PNG gate, 재개 상태를
확인하려면 다음을 실행합니다. QA는 OS 임시 폴더만 사용하며 프로젝트의 `assets/`를
변경하지 않습니다.

```powershell
node tools/asset-pipeline/qa.mjs
```

## 데스크톱 전환 전 점검

아래 명령은 키를 읽거나 외부 요청을 보내지 않습니다. 경로, 로컬 설정 파일, Unreal
프로젝트, Niagara Examples Pack 임포트 여부만 검사합니다. 필수 항목이 없으면 종료 코드
`2`로 끝납니다.

```powershell
node tools/asset-pipeline/preflight.mjs
```

## 외부 실행 명령

모델 단계:

```text
node tools/asset-gen/gen.mjs model --image <concept.png> --texture <true|false> --out <model.glb>
```

Blender 단계:

```text
<blenderExe> --background --python tools/asset-pipeline/blender/cleanup.py -- --input <model.glb> --output <model_clean.fbx> --tri-target <triTarget>
```

자동 리그 단계(설정했을 때):

```text
<autoRig.command> <autoRig.args의 {input}=model_clean.fbx, {output}=model_rigged.fbx 치환값>
```

Unreal 단계:

```text
<ueEditorExe> <uproject> -run=pythonscript -script=tools/asset-pipeline/ue/import_asset.py -AssetPipelineInput=<rigged-or-clean-fbx> -AssetPipelineDestination=/Game/Tamer/Art/Creatures/<ID>/ -AssetPipelineMaterial=<unifiedMaterial> -AssetPipelineTeam=<team> -unattended -nop4
```

UE material의 벡터 파라미터 이름은 현재 `TeamColor` 상수입니다. 공유 material의 이름이 다르면 `ue/import_asset.py`의 `PARAMETER_NAME`만 맞춰 수정하세요.
