# A02 — Trainer Current-Feature Animation Integration Design

## 접근과 확정 에셋

D-0025에 따라 기존 Manny/Quinn Animation Sequence 중 현재 `BP_Trainer` 호출부에
필요한 7개만 retarget한다. 두 `NlaTrack` source preview는 사용하지 않는다.

| 용도 | source (`/Game/Characters/Mannequins/Anims/...`) | target (`/Game/Tamer/Characters/Trainer/Animations/...`) |
|---|---|---|
| Idle | `Unarmed/MM_Idle` | `AS_Trainer160_Idle` |
| Move | `Unarmed/Jog/MF_Unarmed_Jog_Fwd` | `AS_Trainer160_Move` |
| Q/E/R 공통 Command | `Unarmed/Attack/MM_Attack_01` | `AS_Trainer160_Command` |
| LMB Skill1 | `Unarmed/Attack/MM_Attack_02` | `AS_Trainer160_Skill1` |
| RMB Skill2 | `Unarmed/Attack/MM_ChargedAttack` | `AS_Trainer160_Skill2` |
| nonlethal Hit | `Rifle/HitReact/MM_HitReact_Front_Lgt_01` | `AS_Trainer160_Hit` |
| Death | `Death/MM_Death_Front_01` | `AS_Trainer160_Death` |

Idle은 7.57초 비가산 loop, Move는 1.77초 Quinn forward jog, Command/Skill1은
각 1.0초, Skill2는 1.83초, Hit은 0.7초 local-space additive, Death는 1.1초
비가산 clip이다. Move/Command/Skill source에 켜진 root motion은 target에서
사용하지 않는다.

## Retarget foundation

다음 asset을 만든다.

- `/Game/Tamer/Characters/Trainer/Rigs/IKR_Mannequin`
- `/Game/Tamer/Characters/Trainer/Rigs/IKR_Trainer160`
- `/Game/Tamer/Characters/Trainer/Rigs/RTG_Mannequin_To_Trainer160`

Source Skeletal Mesh는 `SKM_Manny_Simple`, target은 `SK_Trainer160_Visual`이다.
두 IK Rig의 chain 이름을 동일하게 하고 아래처럼 지정한다.

| Chain | Source start → end | Target start → end |
|---|---|---|
| `Root` | `pelvis` → `pelvis` | `Hip` → `Hip` |
| `Spine` | `spine_01` → `spine_05` | `Waist` → `Spine02` |
| `Neck` | `neck_01` → `head` | `NeckTwist01` → `Head` |
| `LeftArm` | `clavicle_l` → `hand_l` | `L_Clavicle` → `L_Hand` |
| `RightArm` | `clavicle_r` → `hand_r` | `R_Clavicle` → `R_Hand` |
| `LeftLeg` | `thigh_l` → `ball_l` | `L_Thigh` → `L_ToeBase` |
| `RightLeg` | `thigh_r` → `ball_r` | `R_Thigh` → `R_ToeBase` |

Retarget Root는 source `pelvis`, target `Hip`으로 설정한다. Target의 실제 junction은
`Root → Hip`, 그 아래가 legs용 `Pelvis`와 torso용 `Waist`로 갈라지므로 source
`pelvis`를 target `Pelvis`에 직접 대응시키지 않는다. `Root`와 target `Pelvis`는
별도 motion chain으로 만들지 않고 reference local transform을 유지한다. 이렇게 해야
root-motion translation이 capsule 이동으로 이중 적용되지 않으면서 Hip 아래의 두
해부학 분기가 함께 움직인다. twist bones는 chain endpoint로 지정하지 않고 인접한
deform chain 보간에 맡긴다.

Retargeter target pose는 `RP_Trainer160_MannyA`를 만든다. Translation/scale은
reference pose 그대로 두고 `Hip`의 facing/up orientation, upper arm–forearm–hand,
thigh–calf–foot/toe 방향만 source Manny A-pose에 겹치도록 회전한다. 좌우 대응과
손바닥/무릎/발끝 forward 방향을 확인한 뒤 7개만 `Export Selected Animations`한다.
MF jog도 같은 shared `SK_Mannequin` Skeleton의 Quinn retarget source를 가진 clip이므로
별도 source rig를 만들지 않는다.

모든 target sequence는 `EnableRootMotion=false`, `Force Root Lock=true`,
`Root Motion Root Lock=Anim First Frame`이다. Idle/Move만 loop하고 나머지는 non-loop다.
Hit은 source 계약을 그대로 `Additive Anim Type=Local Space`,
`Base Pose Type=Selected animation frame (local)`, frame `0`으로 유지한다. Hit을
비가산으로 강제 변환하거나 source asset 설정을 변경하지 않는다.

## `ABP_Trainer160`

`/Game/Tamer/Characters/Trainer/Animations/ABP_Trainer160`은
`SK_Trainer160_Visual_Skeleton` 전용이다.

- 변수: `Speed: float`, `bDefeated: bool`.
- `Event Blueprint Update Animation`: `Try Get Pawn Owner → Cast To BP_Trainer` 후
  `Vector Length XY(Get Velocity)`를 `Speed`, owner의 `bTrainerDefeated`를
  `bDefeated`에 복사한다. invalid owner에서는 기존 값을 쓰지 않고 0/false를 유지한다.
- `SM_Locomotion`: `Idle`은 `AS_Trainer160_Idle` loop, `Move`는
  `AS_Trainer160_Move` loop. 전이는 `Speed > 10.0` / `Speed <= 10.0`, crossfade 0.15초다.
- AnimGraph: `SM_Locomotion → Slot(DefaultSlot)`을 false pose로, non-loop
  `AS_Trainer160_Death`를 true pose로 하는 `Blend Poses by Bool(bDefeated,
  Blend Time=0.05)`를 Output Pose에 연결한다. Death는 복귀 전이가 없다. 이 배치는
  활성 Command/Skill/Hit montage보다 Death가 항상 우선하도록 한다.

Command/Skill/Hit은 별도 Montage asset이나 상태를 만들지 않는다. `BP_Trainer`의
다음 helper가 target sequence를 `DefaultSlot` full-body dynamic montage로 한 번만
재생한다.

```text
PlayTrainerOneShot(Sequence: AnimSequenceBase) -> void
  Mesh → Get Anim Instance → Play Slot Animation as Dynamic Montage
  Slot Name=DefaultSlot, Blend In Time=0.10, Blend Out Time=0.15,
  Play Rate=1.0, Loop Count=1, Blend Out Trigger Time=-1.0, Start Time=0.0
```

`Play Animation`으로 Mesh의 `Animation Mode`를 바꾸지 않는다. `Mesh.Anim Class`만
`ABP_Trainer160_C`로 지정하고 A01에서 승인된 Skeletal Mesh, relative transform,
capsule 및 CharacterMovement defaults는 보존한다.

## `BP_Trainer` 정확한 삽입점

기존 command/cooldown/damage/defeat 실행을 먼저 보존한 뒤 다음만 연결한다.

1. Q: 기존 `Q.Pressed → IssueCommand(NewEnumerator1, CommandTestTarget)`의 `then` →
   `PlayTrainerOneShot(AS_Trainer160_Command)`.
2. E: 기존 `E.Pressed → IssueCommand(NewEnumerator2, self)`의 `then` → 같은 Command.
3. R: 기존 `R.Pressed → IssueCommand(NewEnumerator0)`의 `then` → 같은 Command.
   기존 `IssueCommand` enum/target pin과 D-0022 recipient filtering은 바꾸지 않는다.
4. LMB: 기존 cooldown-ready `Branch.True → Set Skill1CooldownRemaining
   (Skill1CooldownDuration)`의 `then` → Skill1. `False`는 계속 아무것도 하지 않는다.
5. RMB: 동일하게 `Branch.True → Set Skill2CooldownRemaining
   (Skill2CooldownDuration)`의 `then` → Skill2. 따라서 cooldown 중 입력은 재생하지 않는다.
6. `ReceiveTamerDamage`: `ApplyHealthDamage → Sequence.then_0 → Branch(IsDead)`의
   현재 비어 있는 `False` → Hit. `True`의 기존
   `GetActorOfClass(BP_WaveManager) → EndDefeat → EnterTrainerDefeat`는 그대로 둔다.
   lethal path에는 Hit 호출을 추가하지 않는다.
7. `EnterTrainerDefeat`의 맨 앞에 `Set bTrainerDefeated=true`만 넣고, 이어서 기존
   `DisableMovement → SetActorEnableCollision(false) → ShowCombatFeedback
   (TRAINER DOWN) → Delay(1.5) → SetActorHiddenInGame(true)`를 그대로 실행한다.

## 도구 경로와 변경 파일

현재 Unreal MCP는 asset/Blueprint/skeletal-mesh 검사 및 Blueprint compile/save는
지원하지만 IK Rig, IK Retargeter, retarget export, Animation Blueprint state-machine
authoring 전용 toolset은 노출하지 않는다. 또한 현재 `BP_Trainer`의
`read_graph_dsl`은 빈 문자열을 반환하지만 `find_nodes`와
`get_connected_subgraph`는 위 실행선을 읽는다. 따라서 구현자는 MCP로 inventory와
사후 검사/compile/save를 수행하고, 지원되지 않는 Editor authoring은 computer-use로
현재 Unreal Editor UI에서 직접 수행한다. owner에게 수동 설정을 전가하지 않으며
`.uasset` binary를 직접 편집하지 않는다.

정확한 생성/수정 파일은 아래뿐이다.

- `docs/design/A02-trainer-current-feature-animation.md`
- `Unreal/Content/Tamer/Characters/Trainer/Rigs/IKR_Mannequin.uasset`
- `Unreal/Content/Tamer/Characters/Trainer/Rigs/IKR_Trainer160.uasset`
- `Unreal/Content/Tamer/Characters/Trainer/Rigs/RTG_Mannequin_To_Trainer160.uasset`
- `Unreal/Content/Tamer/Characters/Trainer/Animations/AS_Trainer160_{Idle,Move,Command,Skill1,Skill2,Hit,Death}.uasset`
- `Unreal/Content/Tamer/Characters/Trainer/Animations/ABP_Trainer160.uasset`
- `Unreal/Content/Tamer/AI/Characters/BP_Trainer.uasset`

`/Game/Characters/Mannequins/**`, A01의 두 `NlaTrack` sequence, `BPC_Command`,
`BPC_Health`, `BP_WaveManager`, input/map은 수정하지 않는다. D-0027에 따라
AnimGraph 자동화가 반복 가능한 방식으로 노출되지 않는 경우에 한해
`Unreal/Source/TamerRuntime/**`의 공용 native animation driver와
`Unreal/Unreal.uproject` module 등록을 허용한다. Blueprint는 기존 gameplay
분기에서 driver를 호출하는 얇은 연결 계층으로 유지한다.

## 테스트 계획

| DoD | 구체 테스트/명령과 기대 결과 |
|---|---|
| 1. 저장 경로 | milestone DoD 1 PowerShell command → exit 0. 추가로 위 Rigs 3개와 target sequence 7개의 정확한 filename이 모두 존재 |
| 2. target ABP/source 보존 | milestone DoD 2 command → exit 0. `git diff --name-only -- Unreal/Content/Characters/Mannequins` → 출력 없음; `git status --short`의 A02 변경은 위 파일 allowlist 안에만 존재 |
| 3. compile/save | MCP `compile_blueprint('/Game/Tamer/Characters/Trainer/Animations/ABP_Trainer160', warnings_as_errors=true)` 및 `compile_blueprint('/Game/Tamer/AI/Characters/BP_Trainer', warnings_as_errors=true)` → errors/warnings 0; 두 asset과 신규 Rigs/Animations의 targeted `save_assets` → true |
| 4. ownership/defaults | MCP asset tags/ObjectTools inspection → target 7개 Skeleton이 `SK_Trainer160_Visual_Skeleton`; Hit만 local-space additive, target 7개 root motion false/force-root-lock true. `BP_Trainer.Mesh`는 `SK_Trainer160_Visual`, `AnimClass=ABP_Trainer160_C`; relative transform, capsule/CharacterMovement defaults는 변경 전 evidence와 동일 |
| 5. graph semantics | MCP `find_nodes` + `get_connected_subgraph` 또는 computer-use graph screenshot으로 위 7개 삽입점 확인. Q/E/R의 기존 enum/target pins, cooldown Branch false paths, lethal/nonlethal 분기, defeat 1.5초 hide chain이 정확히 보존됨 |
| 6. fresh PIE log | A02 PIE 시작 직전 log offset을 기록하고 종료 뒤 milestone DoD 6 PowerShell scan을 fresh segment에 적용 → exit 0, `Blueprint Runtime Error`, `Accessed None`, `Compiler Error` 없음 |
| 7. 사람·Editor preview | 아래 P1→P2→P3을 한 번에 하나씩 완료. 모든 clip에 inverted/explosive limb, severe foot offset, translation drift 없음 |
| 8. 사람·PIE | 아래 G1→G2→G3을 한 번에 하나씩 완료. no T-pose/root drift, command/cooldown/defeat 및 D-0022 recipient 의미 보존 |

### D-0012 preview/PIE 분할

각 handoff는 반드시 한국어 `경로 → 작업 과정 → 방금 만든 내용 → 주의점 → 완료 화면`
순서로 제공하고 owner 결과를 받은 뒤 다음 chunk를 제시한다.

- P1 경로: `/Game/Tamer/Characters/Trainer/Animations/AS_Trainer160_Idle`,
  `AS_Trainer160_Move` (repo `Unreal/Content/Tamer/Characters/Trainer/Animations/`).
  Animation Editor에서 각각 재생해 stance, 양발 접지, loop seam과 forward drift를 확인하고
  Preview Scene의 전신/바닥이 보이는 화면을 받는다.
- P2: 같은 경로의 Command/Skill1/Skill2를 각각 한 번 재생해 서로 구분되고 limb가
  뒤집히지 않는지 확인한다.
- P3: Hit/Death를 재생해 Hit additive가 base pose 위에서 작은 recoil로 보이고 Death가
  non-loop로 마지막 pose를 유지하는지 확인한다.
- G1 경로: `/Game/Tamer/maps/L_TamerLab` (repo
  `Unreal/Content/Tamer/maps/L_TamerLab.umap`). PIE에서 정지 Idle, WASD Move, 정지 복귀와
  capsule 기준 drift 부재를 확인한다.
- G2: PIE에서 Q/E/R 공통 gesture와 기존 명령 결과, ready LMB/RMB 1회 재생 및 cooldown
  중 무재생을 확인한다. selected-only/all-party 동작도 함께 보존되어야 한다.
- G3: nonlethal damage의 Hit, lethal damage의 Death와 약 1.5초 뒤 hide, fresh log의
  오류 부재를 확인한다. lethal 시 Hit가 겹쳐 재생되면 실패다.
