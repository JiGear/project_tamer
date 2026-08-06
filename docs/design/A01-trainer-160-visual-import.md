# A01 — Trainer 160 cm Rigged Visual Import Design

## 접근

`Trainer.160.glb`는 기존 static 변환기와 분리된 skeletal 전용 경로로 처리한다.
Blender 4.5를 `--background --factory-startup`으로 실행해 입력 외 scene data가 섞이지
않게 하고, 다음 검사를 모두 통과한 경우에만 `.blend`, `.fbx`, JSON report를 확정한다.

1. GLB import 직후 armature가 정확히 1개이고 bone 41개, armature modifier와
   vertex groups를 가진 body mesh가 62개인지 확인한다. body 합계 6,987 vertices,
   4,417 triangles 및 각 mesh의 material/skin 연결을 기준선으로 기록한다.
2. 이름이 정확히 `Icosphere`이고 parent, armature modifier, vertex group이 모두 없는
   mesh 한 개만 제거한다. 조건이나 개수가 다르면 추정 삭제하지 않고 실패한다.
3. 62개 body의 evaluated world bounds로 source height를 구하고
   `TargetHeight / SourceHeight`를 rig hierarchy의 최상위 root들에 동일하게
   pre-multiply한다. child local transform, edit/pose bone matrix, weight, action F-curve는
   수정하지 않는다. 이 object-root scale 뒤 높이가 `1.600 m ± 0.02 m`인지 확인한다.
4. action은 `NlaTrack` 1–260, `NlaTrack.001` 1–20 두 개만 허용한다. mesh/rig 기준
   FBX `SK_Trainer160.fbx`와 action-only FBX `SK_Trainer160_NlaTrack.fbx`,
   `SK_Trainer160_NlaTrack_001.fbx`를 각각 만든다. FBX는 `add_leaf_bones=false`,
   deform-only filtering off, `bake_anim_use_nla_strips=false`, sampling step `1.0`,
   simplify `0.0`, `-Y Forward / Z Up`을 사용한다. action FBX는 armature와 해당
   action 하나만 선택해 Unreal에서 두 Animation Sequence를 독립 import한다.
5. GLB의 62 materials 각각에서 `basecolor`, `normal`, `rm`을 PNG로 직접 추출한다.
   embedded FBX texture 복원에 의존하지 않으며 총 `62 × 3 = 186` 파일과 material-role
   mapping을 report에 기록한다. 새 빈 scene에 기준 FBX를 다시 import해
   armature/bone parent graph, 62 skinned parts,
   vertex/triangle 합계, material assignments, 두 action과 frame range, Icosphere 부재,
   높이를 재검사한다. 성공 report에는 source SHA-256, 삭제 목록, scale factor,
   source/processed/round-trip 통계를 포함하고 stdout에 `status: ok`를 출력한다.

PowerShell 공개 진입점은 다음과 같다.

```powershell
param(
  [Parameter(Mandatory)][string] $InputPath,
  [Parameter(Mandatory)][ValidatePattern('^[A-Za-z][A-Za-z0-9_]*$')][string] $AssetName,
  [ValidateRange(0.01, 1000.0)][double] $TargetHeight = 1.6,
  [switch] $Force
)
```

Python 진입점은 `parse_args() -> argparse.Namespace`,
`convert_rigged(asset_name: str, target_height: float) -> dict`,
`verify_fbx(fbx_path: Path, expected: dict) -> dict`, `main() -> None`으로 둔다.
기존 `convert-tripo.ps1`/`tripo_to_unreal.py`의 static 계약은 바꾸지 않는다.
wrapper는 모든 결과를 `C:\develop\project_tamer_assets\.a01-stage-<guid>`에서 먼저
검증하고, 기존 파일별 backup을 만든 뒤 일괄 승격한다. 승격 중 실패하면 모든 final
파일을 이전 hash로 복구하고 staging directory를 제거하며, 성공 JSON에는 staging
path가 한 글자도 남지 않아야 한다.

## Unreal import와 BP 적용

FBX는 Unreal MCP의 지원되는 import API로 `/Game/Tamer/Characters/Trainer`에 새
Skeleton으로 import한다. `.uasset`을 직접 편집하지 않는다. Skeletal Mesh와
Animations를 켜고 `Skeleton=None`, material/texture import on, morph targets off,
normal/tangent import, `Convert Scene` on, `Force Front XAxis` off, animation range는
exported time, bone tracks on, redundant-key removal off로 둔다. 62 mesh node는 한
`SK_Trainer160`의 skinned parts/sections로 유지하며 static mesh로 분리하지 않는다.
정정된 최종 계약은 다음 네 asset이다.

- Skeletal Mesh: `SK_Trainer160_Visual`
- Skeleton: `SK_Trainer160_Visual_Skeleton`
- Animation Sequences: `SK_Trainer160_Visual_Anim_Armature_NlaTrack`,
  `SK_Trainer160_Visual_Anim_Armature_NlaTrack_001`

여기에 `Material_tripo_part_0`–`Material_tripo_part_61` 62개와
`Textures/T_Trainer160_00_BaseColor`–`T_Trainer160_61_RM`의 part별
BaseColor/Normal/RM 186개가 연결되어야 한다. generic action 이름은 A01에서 motion
이름으로 추정 변경하지 않는다. 초기 import 이름이나 크기가 아니라 위 `_Visual`
Skeletal Mesh의 editor bounds가 약 160 cm인지를 최종 단위 판정으로 사용한다.

`/Game/Tamer/AI/Characters/BP_Trainer`의 inherited `Mesh`에서 `Skeletal Mesh
Asset`만 `SK_Trainer160_Visual`로 교체하고 기존 component transform을 먼저 유지한다.
source rig origin 때문에 발이 뜨거나 capsule 아래로 들어갈 때에만 `Mesh`의 relative
location/rotation을 조정하며 capsule, movement, graph는 수정하지 않는다.

기존 `Anim Class`와 `Animation Mode`의 asset path/value를 변경 전 evidence에
기록한다. 새 Skeleton과 호환되면 둘 다 그대로 둔다. 기존 Anim Blueprint의 target
Skeleton이 다르거나 compile/import가 incompatibility를 보고하면 A01 preview의 안전
기본값으로 `Mesh.Anim Class=None`만 설정하고 `Animation Mode` 및 Anim Blueprint
asset 자체는 건드리지 않는다. 이는 T/A-pose를 허용하는 visual-only 상태이며 두 source
Animation Sequence를 BP에 연결하지 않는다. BP를 warnings-as-errors로 compile하고
targeted save한 뒤 실제 최종 `Anim Class`, mesh transform을 evidence에 기록한다.

## 정확한 변경 파일

신규 도구와 설계:

- `scripts/assets/convert-tripo-rigged.ps1`
- `scripts/assets/tripo_rigged_to_unreal.py`
- `docs/design/A01-trainer-160-visual-import.md`

생성 산출물:

- `C:\develop\project_tamer_assets\Blender\SK_Trainer160_source.blend`
- `C:\develop\project_tamer_assets\Exports\FBX\SK_Trainer160.fbx`
- `C:\develop\project_tamer_assets\Exports\FBX\SK_Trainer160_NlaTrack.fbx`
- `C:\develop\project_tamer_assets\Exports\FBX\SK_Trainer160_NlaTrack_001.fbx`
- `C:\develop\project_tamer_assets\Textures\SK_Trainer160\Material_tripo_part_<0..61>_{basecolor,normal,rm}.png`
  (정확히 186개)
- `C:\develop\project_tamer_assets\Reports\SK_Trainer160.json`
- `/Game/Tamer/Characters/Trainer/**`
  → `Unreal/Content/Tamer/Characters/Trainer/**` (이번 import가 생성하는
  위 `_Visual` mesh/Skeleton/Animation Sequence 2개, part 0–61 materials/textures)

수정:

- `/Game/Tamer/AI/Characters/BP_Trainer`
  → `Unreal/Content/Tamer/AI/Characters/BP_Trainer.uasset`

`ABP_Unarmed`을 포함한 기존 Anim Blueprint, Manny/Quinn Skeleton/animation,
retarget asset, `L_TamerLab`, capsule/gameplay Blueprint 및 C++는 수정하지 않는다.

초기 잘못된 단위 import인 아래 다섯 asset은 최종 계약이 아니었다. 2026-08-06
owner의 명시적 승인 후 Unreal AssetTools로만 삭제했으며, registry와 filesystem에서
모두 부재하고 최종 `_Visual` 자산 및 `BP_Trainer` 참조가 보존됐음을 재검증했다.

- `SK_Trainer160.uasset`
- `SK_Trainer160_Skeleton.uasset`
- `SK_Trainer160_Anim_Armature_NlaTrack.uasset`
- `SK_Trainer160_Anim_Armature_NlaTrack_001.uasset`
- `SK_Trainer161.uasset`

이 목록은 `_Visual` 네 asset, 62 materials, 186 textures를 포함하지 않는다.

## 보존 위험과 방어

- armature object와 mesh가 같은 root scale을 두 번 상속하지 않도록 실제 hierarchy의
  최상위 root만 변환하고 evaluated bounds로 전후를 검증한다. Unreal의 cm 환산을
  고려해 Blender/FBX round-trip은 meter, Unreal bounds는 약 160 cm로 확인한다.
- mesh join, weight normalize, modifier apply, pose bake를 하지 않는다. 62-part 구조와
  41개 vertex-group 이름, bone name/parent map이 달라지면 실패하며, FBX round-trip
  weight signature는 소수점 6자리로 정규화한 뒤 정확히 일치해야 한다.
- leaf bone 생성과 deform-only bone 제거를 끈다. action 두 개 외 stale action/NLA가
  발견되거나 FBX take 수가 두 개가 아니면 성공 처리하지 않는다.
- 추출 PNG와 JSON mapping으로 62개의 개별 material과 각 basecolor/normal/rm 연결을
  보존한다. atlas/merge/rename 최적화는 후속 범위다.
- Anim Blueprint Skeleton 불일치는 retarget으로 숨기지 않는다. 위의 조건부
  `Anim Class=None` 외 animation wiring은 하지 않는다.

## 테스트 계획

| DoD | 구체 테스트/명령과 기대 결과 |
|---|---|
| 1. Rigged 변환 | `powershell -NoProfile -File scripts/assets/convert-tripo-rigged.ps1 -InputPath C:\develop\project_tamer_assets\Tripo_Raw\Trainer.160.glb -AssetName SK_Trainer160 -TargetHeight 1.6 -Force` → exit 0, `status: ok`; base FBX와 action FBX 2개 존재. report/round-trip 모두 armature 1, bones 41, skinned meshes 62, actions `NlaTrack:1–260`/`NlaTrack.001:1–20`, removed object는 `Icosphere` 하나, height `1.600 ± 0.02 m`, source와 동일한 vertices/triangles/weights/material 연결 |
| 1. Texture/report | 아래 `Texture/report smoke` → exit 0; JSON mapping은 materials 62개 각각 정확히 `basecolor/normal/rm` 3개, 추출 PNG는 186개이고 모두 존재하며 report 원문에 `.a01-stage-` path 0건 |
| 1. 원자적 승격 | 아래 `Rollback smoke` → injected 변환은 non-zero, 기존 final 191개 파일의 SHA-256 전부 동일, 남은 `.a01-stage-*` directory 0개 |
| 2. Unreal 저장 경로 | 아래 `Final Unreal asset smoke` → exit 0; 최종 `_Visual` mesh/Skeleton/Animation Sequence 2개, materials 62개, textures 186개와 `BP_Trainer` 존재. MCP inspection에서 mesh bounds 약 160 cm, 각 material의 BaseColor/Normal/RM 연결 확인. 초기 잘못된 단위 자산 다섯 개는 owner 승인 후 삭제되어 registry/filesystem 모두 부재 |
| 3. Blueprint compile/save | Unreal MCP `compile_blueprint('/Game/Tamer/AI/Characters/BP_Trainer', warnings_as_errors=true)` → success, errors 0, warnings 0. 이어 `save_assets(['/Game/Tamer/AI/Characters/BP_Trainer'])` → `returnValue=true`. inspection에서 inherited `Mesh.Skeletal Mesh Asset=SK_Trainer160_Visual`; incompatible일 때만 `Anim Class=None`, source clips 미연결 |
| 변경 범위 | PowerShell `git diff --check` → exit 0, 출력 없음. `git status --short` → 이 문서의 정확한 변경 파일과 milestone-owned evidence 외 변경 없음 |
| 4. 사람·PIE | 오너가 `L_TamerLab`에서 PIE 시작 → player-controlled Trainer가 새 160 cm 외형이고 old mannequin이 아니며 capsule 안/지면 근처에 있고 movement input을 받음. T/A-pose 또는 미완성 animation quality는 실패 사유가 아님. 전체 캐릭터·capsule 관계와 플레이 화면이 보이는 screenshot 한 장으로 확인 |

`Texture/report smoke` (PowerShell):

```powershell
$reportPath = 'C:\develop\project_tamer_assets\Reports\SK_Trainer160.json'
$raw = Get-Content -LiteralPath $reportPath -Raw
$report = $raw | ConvertFrom-Json
$materials = @($report.source_texture_mapping.PSObject.Properties)
if ($report.status -ne 'ok' -or $materials.Count -ne 62 -or $raw -match '\.a01-stage-') { exit 1 }
foreach ($material in $materials) {
    $roles = @($material.Value.PSObject.Properties)
    if ($roles.Count -ne 3 -or @(Compare-Object @('basecolor','normal','rm') @($roles.Name)).Count) { exit 2 }
    foreach ($role in $roles) { if (-not (Test-Path -LiteralPath $role.Value -PathType Leaf)) { exit 3 } }
}
if ((Get-ChildItem -LiteralPath 'C:\develop\project_tamer_assets\Textures\SK_Trainer160' -File -Filter '*.png').Count -ne 186) { exit 4 }
exit 0
```

`Rollback smoke` (PowerShell):

```powershell
$assetRoot = 'C:\develop\project_tamer_assets'
$finals = @(
    "$assetRoot\Blender\SK_Trainer160_source.blend",
    "$assetRoot\Exports\FBX\SK_Trainer160.fbx",
    "$assetRoot\Exports\FBX\SK_Trainer160_NlaTrack.fbx",
    "$assetRoot\Exports\FBX\SK_Trainer160_NlaTrack_001.fbx",
    "$assetRoot\Reports\SK_Trainer160.json"
) + @(Get-ChildItem -LiteralPath "$assetRoot\Textures\SK_Trainer160" -File -Filter '*.png' | ForEach-Object FullName)
$before = @{}; foreach ($file in $finals) { $before[$file] = (Get-FileHash -Algorithm SHA256 -LiteralPath $file).Hash }
$env:A01_PROMOTION_FAIL_AFTER = '1'
& powershell -NoProfile -File scripts/assets/convert-tripo-rigged.ps1 -InputPath "$assetRoot\Tripo_Raw\Trainer.160.glb" -AssetName SK_Trainer160 -TargetHeight 1.6 -Force
$injectedExit = $LASTEXITCODE
Remove-Item Env:A01_PROMOTION_FAIL_AFTER -ErrorAction SilentlyContinue
if ($injectedExit -eq 0) { exit 1 }
foreach ($file in $finals) { if ((Get-FileHash -Algorithm SHA256 -LiteralPath $file).Hash -ne $before[$file]) { exit 2 } }
if (Get-ChildItem -LiteralPath $assetRoot -Directory -Filter '.a01-stage-*') { exit 3 }
exit 0
```

`Final Unreal asset smoke` (PowerShell):

```powershell
$trainer = 'Unreal/Content/Tamer/Characters/Trainer'
$required = @(
    "$trainer/SK_Trainer160_Visual.uasset",
    "$trainer/SK_Trainer160_Visual_Skeleton.uasset",
    "$trainer/SK_Trainer160_Visual_Anim_Armature_NlaTrack.uasset",
    "$trainer/SK_Trainer160_Visual_Anim_Armature_NlaTrack_001.uasset",
    'Unreal/Content/Tamer/AI/Characters/BP_Trainer.uasset'
)
foreach ($path in $required) { if (-not (Test-Path -LiteralPath $path -PathType Leaf)) { exit 1 } }
if ((Get-ChildItem -LiteralPath $trainer -File -Filter 'Material_tripo_part_*.uasset').Count -ne 62) { exit 2 }
if ((Get-ChildItem -LiteralPath "$trainer/Textures" -File -Filter 'T_Trainer160_*.uasset').Count -ne 186) { exit 3 }
exit 0
```
