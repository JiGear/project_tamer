# A02–C05 확정 기능 구현 목록

작성일: 2026-08-06 KST
범위: A02 완료 후 C05 완료까지
상태 기준: 문서 정본 + 저장소 asset 목록 + 최신 Unreal 로그 + owner PIE 증거

## 1. 목표

이미 검증된 M5/D-0022 전투 계약을 다시 만들지 않고 유지하면서 다음 두 묶음을
완성한다.

1. **A02:** 현재 `BP_Trainer` 기능에 필요한 애니메이션 표현만 추가한다.
2. **C05:** 공통 명령 이벤트를 표준화하고, 두 고정 늑대 개체 중 선택된 개체만
   `WindRush`에 반응하는 세로 슬라이스를 만든다.

새 기능의 구현 순서는 **A02 → 기존 명령 계약 동결 → C05 schema → C05 event →
WindRush → 통합 회귀**로 고정한다.

## 2. 이미 확정·구현·검증된 기준선 — 재구현 금지

아래 기능은 새로 만들지 않는다. A02/C05 작업 후 회귀 여부만 확인한다.

### 파티와 선택

- 현재 실제 Allied 파티원은 세 마리다.
- 숫자키 `1`–`9`는 occupied slot만 직접 선택한다.
- `0`은 명시적인 전체 파티 선택이며 내부 선택 인덱스 `-1`을 사용한다.
- `Tab`은 HUD의 1–5/6–9 페이지를 전환하며 실제 선택 대상을 바꾸지 않는다.
- 비어 있는 슬롯은 실제 명령 수신자가 될 수 없다.

### 명령과 Behavior Tree

- `Q`: lock-on 대상을 향한 `AttackTarget`.
- `E`: Trainer를 향한 `Follow`.
- `R`: `FreeHunt` 수동 복귀.
- `Follow` 도착과 사망/무효 target 정리는 자동으로 `FreeHunt`에 복귀한다.
- 선택 모드에서는 선택한 한 마리만 Q/E/R을 받는다.
- 전체 선택에서는 세 마리 모두 Q/E/R을 받는다.
- Middle Mouse는 hostile lock-on을 갱신하고 성공/실패 feedback을 표시한다.
- target이 없을 때 `NO LOCK-ON TARGET`을 표시하고 runtime error를 내지 않는다.
- 기존 Blackboard `CommandState`, `CommandTarget`, `TargetActor`와
  `BT_LearningAI` 계약을 유지한다.

### 전투·매치·HUD

- 기본 공격, Allied Down/Revive, wave, boss Phase/HP, Victory/Defeat가 존재한다.
- Defeat 뒤 AI와 revive가 다시 시작되지 않는다.
- Victory/Defeat 뒤 `Enter` 재시작이 존재한다.
- Trainer Skill1/Skill2 cooldown과 HUD bar가 존재한다.
- `WBP_TamerHUD.ShowCombatFeedback`을 새 C05 feedback에 재사용할 수 있다.

## 3. A02 — 구현해야 하는 확정 기능

### A02-1. Retarget 기반

- 로컬 Manny/Quinn animation inventory만 source로 사용한다.
- source/target IK Rig와 IK Retargeter를 만든다.
- target은 `SK_Trainer160_Visual_Skeleton`이다.
- 현재 기능에 필요한 clip만 target Animation Sequence로 생성한다.
- imported generic `NlaTrack` 두 개는 runtime에 사용하지 않는다.
- 외부 animation pack이나 유료 asset을 추가하지 않는다.

### A02-2. Trainer locomotion

- target Skeleton용 `ABP_Trainer160`을 만든다.
- stationary 상태는 Idle이다.
- WASD 이동 시 horizontal velocity 기반 Move로 전환한다.
- 이동이 멈추면 Idle로 돌아온다.
- root motion은 끈다.
- 실제 이동 authority는 기존 `CharacterMovement`가 유지한다.

### A02-3. 기존 입력의 animation presentation

- Q/E/R은 하나의 provisional command-issuing gesture를 공유한다.
- 기존 `IssueCommand` enum/target 인자는 바꾸지 않는다.
- LMB Skill1과 RMB Skill2는 서로 다른 provisional visual을 사용한다.
- Skill1/Skill2 animation은 기존 cooldown-ready branch가 입력을 수락했을 때만
  한 번 재생한다.
- cooldown 중 입력은 animation을 다시 재생하지 않는다.
- animation은 gameplay call을 대체하지 않는 presentation side effect다.

### A02-4. Hit와 Defeat

- nonlethal Trainer damage는 hit animation을 재생한다.
- lethal damage는 hit와 중복되지 않고 defeat animation으로 진입한다.
- 기존 Defeat 처리와 약 1.5초 뒤 hide를 유지한다.
- defeat 뒤 locomotion으로 돌아가지 않는다.

### A02-5. A02 완료 조건

- `ABP_Trainer160`과 `BP_Trainer` warnings-as-errors compile 성공.
- target asset save 성공.
- `BP_Trainer.Mesh`는 `SK_Trainer160_Visual`을 유지한다.
- `AnimClass=ABP_Trainer160_C`.
- 기존 mesh relative transform, capsule, movement defaults 유지.
- target sequences의 Skeleton과 root-motion 상태 확인.
- Q/E/R, LMB/RMB, hit/defeat execution order graph inspection.
- owner Editor preview에서 inverted limbs, explosive pose, severe foot offset,
  translation drift 없음.
- owner PIE에서 no T-pose, idle/move, command/skill/hit/death 표현과 기존 gameplay
  동작 동시 확인.

## 4. C05 — 구현해야 하는 확정 기능

### C05-1. Canonical command schema

다음 User Defined Enum을 생성한다.

- `E_TamerCommandType`: `Attack`, `Defend`, `Follow`, `Move`
- `E_TamerRecipientScope`: `Single`, `Team`
- `E_TamerCommandTargetType`: `Enemy`, `Trainer`, `AllyMonster`, `Self`,
  `Position`, `None`
- `E_TamerCommandArt`: `WindRush`, `PackHowl`

다음 User Defined Struct를 생성한다.

`S_TamerCommandEvent`

| 필드 | 타입 |
|---|---|
| `CommandType` | `E_TamerCommandType` |
| `RecipientScope` | `E_TamerRecipientScope` |
| `Recipients` | `Actor Object Reference` Array |
| `CommandTargetType` | `E_TamerCommandTargetType` |
| `CommandTargetActor` | `Actor Object Reference` |
| `CommandTargetPosition` | `Vector` |
| `ContextTags` | `Gameplay Tag Container` |

- `Issuer`와 `CommandSequence`는 canonical Struct에 넣지 않는다.
- C05에서는 `ContextTags`를 빈 container로 발행한다.
- Enum 저장 확인 후 Struct를 만들고, Struct 저장 확인 후 Blueprint 배선을 시작한다.

### C05-2. 기존 명령을 canonical event로 변환

- `BPC_Command.IssueCommand(NewCommand, NewTarget)` 공개 signature와 호출부를
  유지한다.
- 기존 selected/all-party filter를 한 번만 실행해 `ResolvedRecipients`를 만든다.
- 동일한 `ResolvedRecipients`를 기존 Blackboard write와 canonical event에 사용한다.
- 기존 Blackboard write를 먼저 수행한다.
- `AttackTarget → Attack + Enemy`로 변환한다.
- `Follow → Follow + Trainer`로 변환한다.
- `FreeHunt`는 기존 reset/default behavior로 유지하며 가짜 `Move` event를 만들지
  않는다.
- 변환 가능한 command만 각 실제 recipient의 `ReceiveCommandEvent`로 전달한다.
- `LastCommandEvent`는 debugger 관찰용이며 gameplay authority가 아니다.

### C05-3. 고정 늑대 A/B 개체차

현재 파티 등록 index를 이용해 결정적으로 초기화한다.

- index 0 — `Wolf A`, command arts `[WindRush]`
- index 1 — `Wolf B`, command arts `[WindRush, PackHowl]`
- 그 외 — C05 command art 없음

- 포획, random roll, DataTable 일반화는 하지 않는다.
- `PackHowl`은 보유 목록만 확인하고 C05에서는 실행하지 않는다.
- restart 뒤에도 초기화 결과가 중복되지 않고 동일해야 한다.

### C05-4. WindRush

발동 조건:

- recipient가 Down 상태가 아님.
- `OwnedCommandArts`에 `WindRush`가 있음.
- `CommandType=Attack`.
- `RecipientScope=Single`.
- `Recipients`가 Self를 포함함.
- `CommandTargetType=Enemy`.
- target Actor가 valid이고 Self가 아님.
- target이 최대 사거리 안에 있음.
- cooldown이 끝남.

발동 결과:

- target 방향으로 horizontal dash.
- 짧은 Scale pulse.
- 기존 `BPI_Damageable.ReceiveTamerDamage`를 통한 보너스 피해 1회.
- HUD에 `WIND RUSH — Wolf A/B` feedback.

Cooldown fallback:

- cooldown 중에는 dash, Scale pulse, 보너스 피해만 생략한다.
- 기존 `AttackTarget` Blackboard와 기본 공격은 계속 수행한다.
- cooldown feedback은 `WIND RUSH COOLDOWN — ATTACK CONTINUES`.
- Team scope에서는 `WindRush`가 발동하지 않는다.

TD-004 provisional 값은 `BP_LearningAI`의 `C05|BalanceTemp` 기본값 한 곳에 둔다.

- cooldown: `5.0 s`
- 최대 사거리: `1000 cm`
- horizontal impulse: `1200 cm/s`
- 보너스 피해: `10`
- Scale: `1.25`
- pulse: `0.25 s`

### C05-5. C05 완료 조건

- 변경 Blueprint warnings-as-errors compile 성공.
- 모든 신규/변경 asset targeted save 성공.
- selected Wolf A/B의 Single Attack에서 해당 개체만 `WindRush` 발동.
- Wolf B가 `[WindRush, PackHowl]` 목록을 유지하지만 `PackHowl`은 미실행.
- cooldown 중 재명령에서 기본 공격 유지.
- Team Attack에서 기본 공격만 실행되고 `WindRush` 미발동.
- 기존 Q/E/R, Follow 자동복귀, FreeHunt, `0`, `Tab`, Down/Revive 회귀 없음.
- A02 command gesture와 C05 recipient/command-art semantics가 동시에 작동.
- restart 뒤 파티 3명, 중복 등록 없음.
- fresh PIE segment에 `Blueprint Runtime Error`, `Accessed None`,
  `Compiler Error` 없음.

## 5. 명시적 비범위

A02–C05에서 다음 기능은 구현하지 않는다.

- Link(F)와 mana/trigger/effect loop
- tactics profile
- capture와 random command-art farming
- evolution
- full DataTable authoring/generalization
- `PackHowl` 실제 실행
- 신규 art/sound asset 제작
- animation notify 기반 impact timing
- jump/fall, weapon combat, facial animation
- bespoke Q/E/R animation 3종
- 외부 animation pack 구매/다운로드
- 기존 mannequin source asset 수정
- C++ 도입
- R1/R2/R3 기능 선행 구현

## 6. 실행 순서와 writer 소유권

1. 기존 dirty `BP_Trainer`/`BP_LearningAI`의 hash, compile, graph 기준선을 기록한다.
2. owner가 unsupported Editor 작업인 IK Rig 2개, Retargeter, target sequence 7개를
   검증 크기별로 생성·저장한다.
3. A02-dev GPT/Codex 한 명이 `BP_Trainer`의 `bTrainerDefeated`와
   `PlayTrainerOneShot` scaffold를 작성한다.
4. owner가 `ABP_Trainer160`을 생성해 scaffold를 참조하도록 연결한다.
5. 동일한 A02-dev가 `BP_Trainer`의 AnimClass와 Q/E/R, Skill1/2, Hit/Death 배선을
   완성한다.
6. read-only review와 필요 시 동일 writer의 fix 1회를 수행한다.
7. A02 compile/save/owner preview·PIE가 끝난 뒤 `BP_Trainer` writer를 종료하고,
   D-0022 selected/all-party 기준선을 다시 실행해 Q/E/R callsite를 동결한다.
8. owner가 C05 Enum 4개를 생성·저장한다.
9. owner가 `S_TamerCommandEvent`를 생성·저장한다.
10. C05-dev GPT/Codex 한 명이 C05 Blueprint를 작성한다.
11. read-only review 후 필요 시 동일 writer의 fix 1회를 수행한다.
12. A02 + D-0022 + C05 통합 PIE를 한 번 수행한다.

동시에 두 writer가 `BP_Trainer`, `BPC_Command`, `BPC_Party`, `BP_LearningAI`를
수정하지 않는다.

## 7. 현재 실제 상태

### 확인됨

- A01의 Trainer mesh/material/texture asset은 존재한다.
- `docs/design/A02-trainer-current-feature-animation.md`가 생성되어 source clip,
  retarget chain, AnimBP, `BP_Trainer` 삽입점과 test plan이 확정됐다.
- `BP_Trainer.uasset`과 `BP_LearningAI.uasset`은 작업 트리에서 수정 상태다.
- Unreal Editor는 실행 중이다.
- 최신 로그에서 새 A02 compile/runtime error 증거는 찾지 못했다.

### 아직 없음

- `Unreal/Content/Tamer/Characters/Trainer/Rigs/**`
- `Unreal/Content/Tamer/Characters/Trainer/Animations/**`
- `ABP_Trainer160`
- C05 Enum 4개
- `S_TamerCommandEvent`

따라서 다음 제품 작업은 C05가 아니라 **A02 retarget foundation**이다. 그 전에
dirty asset preflight baseline을 기록한다.
