# C05 — Combat v0.5 Vertical Slice Design

## 전제와 경계

- 실행 전 `M5/D-0022` 3인 기준선 PIE가 먼저 통과해야 한다. 미완료이면 TD-001에
  따라 C05의 의존 경로만 멈추고 문서·검사 같은 독립 작업만 계속한다.
- D-0031에 따라 canonical schema는 native reflected type으로 구현하고,
  Blueprint는 얇은 통합 레이어로 유지한다. 기존 `E_TamerCommand`, Q/E/R 입력,
  `BB_LearningAI.CommandState`/`CommandTarget`, `BT_LearningAI`의
  `AttackTarget`/`Follow`/`FreeHunt` 계약은 교체하지 않는다.
- C05는 공용 이벤트 경계를 추가하고 `WindRush` 한 개만 세로 검증한다. Link(F),
  전술, 포획, 진화, DataTable 일반화와 `PackHowl` 실행은 범위 밖이다.
- 현재 파티원은 레벨 배치된 동일 `BP_LearningAI` 클래스다. 맵을 수정하지 않고
  `PartyMembers` 등록 인덱스 0/1을 같은 종 테스트 개체 A/B로 고정 초기화한다.

## 접근

### Step 1 — 공용 명령 이벤트

Notion 정본의 의미를 다음 native reflected 스키마로 고정한다.

| 타입/필드 | 타입 또는 값 |
|---|---|
| `E_TamerCommandType` | `Attack`, `Defend`, `Follow`, `Move` |
| `E_TamerRecipientScope` | `Single`, `Team` |
| `E_TamerCommandTargetType` | `Enemy`, `Trainer`, `AllyMonster`, `Self`, `Position`, `None` |
| `E_TamerCommandArt` | `WindRush`, `PackHowl` |
| `S_TamerCommandEvent.CommandType` | `E_TamerCommandType` |
| `.RecipientScope` | `E_TamerRecipientScope` |
| `.Recipients` | `Actor Object Reference` Array |
| `.CommandTargetType` | `E_TamerCommandTargetType` |
| `.CommandTargetActor` | `Actor Object Reference` |
| `.CommandTargetPosition` | `Vector` |
| `.ContextTags` | `Gameplay Tag Container` |

`Issuer`와 `CommandSequence`는 정본 필드가 아니고 C05에 중복 실행 문제가 없으므로
이번 Struct에 넣지 않는다. `ContextTags`는 C05에서 빈 컨테이너로 발행하며 새 태그나
Config 변경을 만들지 않는다.

`BPC_Command.IssueCommand(NewCommand: E_TamerCommand, NewTarget: Actor)`의 공개
시그니처와 기존 호출부는 그대로 둔다. 함수 안에서 기존 선택 필터를 한 번만 실행해
`ResolvedRecipients`를 만들고, 그 동일 배열을 Blackboard 기록과 공용 이벤트 양쪽에
사용한다. 실행 순서는 다음과 같다.

1. `SelectedPartyIndex >= 0`이면 실제 유효한 한 개체와 `Single`, `-1`이면 현재 파티
   전체와 `Team`을 만든다.
2. 기존 루프로 모든 실제 수신자의 `CommandState`/`CommandTarget`을 먼저 기록한다.
   이후 명령기 조건·쿨타임에서 실패해도 이 경로에는 조기 반환하지 않는다.
3. `AttackTarget → Attack + Enemy`, `Follow → Follow + Trainer`로 변환한다.
4. `FreeHunt`는 정본에 없는 가짜 `Move` 이벤트로 바꾸지 않는다. R은 기존 Blackboard
   초기화/BT 기본 상태 복귀만 수행한다.
5. 변환 가능한 경우에만 완성된 Struct를 각 실제 수신자의
   `ReceiveCommandEvent`에 전달한다.

추가 함수 시그니처:

- `BuildCanonicalCommandEvent(LegacyCommand: E_TamerCommand, Target: Actor,
  ResolvedRecipients: Actor[], Scope: E_TamerRecipientScope) ->
  (bEmitEvent: Boolean, CommandEvent: S_TamerCommandEvent)`
- `BP_LearningAI.ReceiveCommandEvent(CommandEvent: S_TamerCommandEvent)`

`BPC_Command.LastCommandEvent: S_TamerCommandEvent`를 디버거 관찰용으로 저장하되,
판정의 소유권이나 정본 필드로 사용하지 않는다.

### Step 2 — 고정 개체 A/B와 WindRush

`BPC_Party.RegisterMember(Member: BP_LearningAI)`의 기존 시그니처와 중복 방지는
유지한다. `AddUnique`가 돌려준 실제 인덱스를 native
`UTamerCommandArtComponent.InitializeForPartySlot`에 전달해 재시작에도 결과가
결정적이고 멱등하게 만든다.

- `UTamerCommandArtComponent.InitializeForPartySlot(PartySlotIndex: Integer)`
  - index 0: `C05InstanceLabel=Wolf A`, `OwnedCommandArts=[WindRush]`
  - index 1: `C05InstanceLabel=Wolf B`,
    `OwnedCommandArts=[WindRush, PackHowl]`
  - 그 외: 빈 목록. `PackHowl`은 보유 데이터만 검증하고 실행하지 않는다.
- `UTamerCommandArtComponent.TryBeginWindRush(CommandEvent, bIsDown)`
  → `FTamerWindRushExecution`

`TryBeginWindRush`는 `IsDown=false`, `OwnedCommandArts`에 `WindRush` 포함,
`Attack + Single`, `Recipients Contains Self`, `Enemy`, 유효하며 Self가 아닌
`CommandTargetActor`, 사거리 안, 쿨타임 종료를 모두 만족할 때만 발동한다. 발동 시
component는 대상 방향 수평 launch velocity, bonus damage, visual scale,
pulse duration을 payload로 반환한다. 얇은 Blueprint adapter가 그 값으로
`Launch Character`, 짧은 Scale pulse, 기존
`BPI_Damageable.ReceiveTamerDamage`를 통한 1회 보너스 피해를 수행한다. HUD는 기존
`WBP_TamerHUD.ShowCombatFeedback(Message: Text)`/`HideCombatFeedback`를 재사용해
`WIND RUSH — Wolf A/B`를 표시한다. 따라서 신규 아트·사운드나 Widget 수정 없이
HUD와 돌진/Scale 두 채널을 얻는다.

쿨타임은 `Get Game Time in Seconds`와 `WindRushCooldownEndTime`으로 판단한다.
쿨타임 중에는 HUD에 `WIND RUSH COOLDOWN — ATTACK CONTINUES`만 표시하고 돌진,
Scale, 보너스 피해를 실행하지 않는다. Step 1에서 이미 쓴 `AttackTarget` Blackboard
값은 유지되므로 기본 공격은 계속된다.

TD-004 임시 밸런스값은 노드 리터럴로 흩뜨리지 않고 component의
`Tamer|Command Art|Balance Temp` editable defaults에 둔다: 쿨타임 5.0 s,
최대 사거리 1000 cm,
수평 impulse 1200 cm/s, 보너스 피해 10, Scale 1.25, pulse 0.25 s. 이는 시스템
계약이나 최종 밸런스가 아니며 정식 밸런스 패스에서 교체한다.

## 정확한 변경 파일

신규:

- `Unreal/Source/TamerRuntime/Public/TamerCommandTypes.h`
- `Unreal/Source/TamerRuntime/Public/TamerCommandEventLibrary.h`
- `Unreal/Source/TamerRuntime/Private/TamerCommandEventLibrary.cpp`
- `Unreal/Source/TamerRuntime/Public/TamerCommandArtComponent.h`
- `Unreal/Source/TamerRuntime/Private/TamerCommandArtComponent.cpp`
- `Unreal/Source/TamerEditor/Public/TamerCommandSchemaAuditCommandlet.h`
- `Unreal/Source/TamerEditor/Private/TamerCommandSchemaAuditCommandlet.cpp`

수정:

- `/Game/Tamer/Party/BPC_Command`
  → `Unreal/Content/Tamer/Party/BPC_Command.uasset`
- `/Game/Tamer/Party/BPC_Party`
  → `Unreal/Content/Tamer/Party/BPC_Party.uasset`
- `/Game/Tamer/AI/Characters/BP_LearningAI`
  → `Unreal/Content/Tamer/AI/Characters/BP_LearningAI.uasset`
- `docs/design/C05-combat-v05-vertical-slice.md`

`E_TamerCommand`, `BB_LearningAI`, `BT_LearningAI`, `BTS_FindPlayer`,
`BTT_AttackTarget`, `BP_Trainer`, `WBP_TamerHUD`, `L_TamerLab`은 수정하지 않는다.

## Native schema boundary

D-0031 supersedes the former User Defined Enum/Struct prerequisite. UHT owns
the reflected types, `UTamerCommandEventLibrary` owns Attack/Follow event
construction and invariant validation, and a headless editor commandlet checks
the exact enumerators and seven reflected fields. No schema `.uasset` or manual
owner authoring is required before Blueprint integration.

## 테스트 계획

| DoD | 구체 테스트/명령과 기대 결과 |
|---|---|
| Blueprint compile | MCP `compile_blueprint(warnings_as_errors=true)`를 `BPC_Command`, `BPC_Party`, `BP_LearningAI`에 각각 실행 → 모두 `success=true`, error/warning 0 |
| Targeted save | MCP `save_assets`에 위 신규 5개와 수정 Blueprint 3개 경로를 명시 → `returnValue=true`, 실패 0 |
| Whitespace | PowerShell `git diff --check` → exit 0, 출력 없음 |
| Path allowlist | PowerShell `git status --short` → 변경이 이 문서의 정확한 변경 파일 및 마일스톤이 허용한 evidence 문서 안에만 존재 |
| 이벤트 의미 | PIE/Blueprint Debugger에서 선택 Q는 `Attack/Single/Recipients[1]/Enemy`, `0`+Q는 `Attack/Team/Recipients[3]/Enemy`, E는 `Follow/.../Trainer`; R은 기존 `FreeHunt` 복귀이며 가짜 canonical event 없음 |
| 슬롯 1 발동 | 슬롯 1 선택→적 lock-on→Q → Wolf A만 HUD 문구와 dash/Scale pulse, 기본 `AttackTarget`도 유지 |
| 슬롯 2 고정 목록 | 슬롯 2 선택→Debugger에서 `[WindRush, PackHowl]` 확인→Q → Wolf B만 `WindRush`; `PackHowl` 미실행 |
| 쿨타임 fallback | 같은 슬롯에서 5초 안에 Q 재입력 → 발동 시각 피드백/보너스 피해 없음, cooldown HUD 표시, 기존 공격 추적·기본 피해는 계속 |
| Q/E/R·BT 회귀 | 선택 Q, E 도착 후 자동 FreeHunt, 수동 R, 적 사망 후 FreeHunt를 차례로 실행 → 기존 Blackboard/BT 복귀 동일 |
| 전체/Tab 회귀 | `0` 전체 선택으로 Q/E/R 수신자 3명 확인, Tab 왕복 후 기존 선택 유지 → Team 공격에서는 WindRush 미발동 |
| 재시작/오류 | Enter 재시작 뒤 파티 3명·중복 없음 확인; 최신 PIE log에서 `Blueprint Runtime Error`, `Accessed None`, `Compiler Error` 검색 → 0건 |

TD-003 조건인 Self/같은 팀 타깃이 재발하면 C05 이벤트 탓으로 가정하지 않는다.
`Array Element != Controlled Pawn`, 후보 team 비교, collision, distance filter 배선을
즉시 진단하고 해결한 뒤 위 회귀를 다시 수행한다.

Step 2 PIE 전 항목 통과가 C05의 오너 컨펌 경계이며, 그 전에는 Step 3 Link(F)나 R1
데이터 확장으로 넘어가지 않는다.
