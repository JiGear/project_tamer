# C05 — Combat v0.5 Vertical Slice

## Objective

현재 M5 전투를 유지한 채 Notion 「전투 시스템 v0.5」의 공용 명령 이벤트를
표준화하고, 같은 종 테스트 개체 두 마리 중 선택된 개체만 `WindRush` 명령기에
반응하는 최소 세로 슬라이스를 만든다.

## Dependency And Cursor

- Dependency: M5/D-0022의 3인 기준선 PIE 확인
- Scope: `order-combat-v05.md` Step 0~2
- Complexity: `complex`
- Source:
  - Notion 「전투 시스템 v0.5」 및 스키마 부록
  - `docs/orders/order-combat-v05.md`

## Owned Paths

- `Unreal/Content/Tamer/Party/BPC_Command.uasset`
- `Unreal/Content/Tamer/Party/BPC_Party.uasset`
- `Unreal/Content/Tamer/AI/Characters/BP_LearningAI.uasset`
- `Unreal/Source/TamerRuntime/Public/TamerCommandTypes.h`
- `Unreal/Source/TamerRuntime/Public/TamerCommandEventLibrary.h`
- `Unreal/Source/TamerRuntime/Private/TamerCommandEventLibrary.cpp`
- `Unreal/Source/TamerRuntime/Public/TamerCommandArtComponent.h`
- `Unreal/Source/TamerRuntime/Private/TamerCommandArtComponent.cpp`
- `Unreal/Source/TamerRuntime/TamerRuntime.Build.cs`
- `Unreal/Source/TamerEditor/Public/TamerCommandSchemaAuditCommandlet.h`
- `Unreal/Source/TamerEditor/Private/TamerCommandSchemaAuditCommandlet.cpp`
- `docs/design/C05-combat-v05-vertical-slice.md`
- `docs/milestones/C05-combat-v05-vertical-slice.md`
- `docs/devlog/**`

`BP_Trainer`, `BB_LearningAI`, `BT_LearningAI`, `BTS_FindPlayer`,
`BTT_AttackTarget`, `WBP_TamerHUD`, and `L_TamerLab` are read-only in C05.

## Non-goals

- Link(F), 전술 프로필, 장신구, 포획, 진화
- 전체 DataTable/랜덤 명령기 파밍
- 기존 Q/E/R 및 Behavior Tree의 전면 재작성
- 신규 아트·사운드 에셋 제작

## Implementation Order

### 0. M5 baseline gate

1. 슬롯 1~3 선택과 `0` 전체 선택을 확인한다.
2. 선택 개체만 Q/E/R을 받고, 전체 선택에서는 세 개체가 모두 받는지 확인한다.
3. `Tab` 페이지 전환 후 선택이 유지되는지 확인한다.
4. 재시작 뒤 파티 중복, Blueprint Runtime Error, `Accessed None`이 없는지 확인한다.

### 1. Canonical command event

1. D-0031 native `UENUM/USTRUCT` 설계를 구현한다.
2. 공용 이벤트 필드는 `CommandType`, `RecipientScope`, `Recipients`,
   `CommandTargetType`, `CommandTargetActor`, `CommandTargetPosition`,
   `ContextTags`로 고정한다.
3. `Issuer`와 `CommandSequence`가 필요하면 런타임 메타데이터로 분리한다.
4. 기존 `E_TamerCommand` 입력을 공용 이벤트로 변환하되 Q/E/R과 Blackboard 계약은
   유지한다.
5. 수신자 목록은 `BPC_Command`의 기존 선택/전체 필터 결과를 그대로 사용한다.

### 2. WindRush vertical slice

1. native `UTamerCommandArtComponent`로 같은 종 테스트 개체 A/B를 고정 구성한다.
2. A는 `WindRush`, B는 `WindRush + PackHowl` 소유 상태로 만들되 이 단계에서는
   `WindRush`만 실행한다.
3. `Attack + Single + Recipients contains Self`일 때만 `WindRush`를 시도한다.
4. 쿨타임이면 명령기만 건너뛰고 기존 `AttackTarget` 기본 명령은 반드시 수행한다.
5. 기존 에셋만으로 HUD 문구와 명확한 임시 시각 피드백 두 채널을 제공한다.
6. 기본 공격, Follow, FreeHunt, 선택/전체 명령 회귀를 확인한다.

## Schema prerequisite

D-0031 removes the manual User Defined Enum/Struct prerequisite. Native UHT
types must pass compile and the reflection commandlet before Blueprint wiring.

## Definition of Done

### Automated/editor gates

1. Hidden UBT `UnrealEditor Win64 Development` compile
   - Expected: exit code 0, UHT and both Tamer modules link successfully
2. Headless `-run=TamerCommandSchemaAudit -NoAssetRegistryCache`
   - Expected: exit code 0, four `ENUM_OK`, one `STRUCT_OK Fields=7`,
     `TAMER_COMMAND_SCHEMA_SUMMARY Valid=true`
3. 모든 변경 Blueprint에 `compile_blueprint(warnings_as_errors=true)` 실행
   - Expected: 모든 에셋 `success=true`, error/warning 0
4. 변경 에셋에 targeted save 실행
   - Expected: 저장 실패 0
5. Blueprint graph inspection
   - Expected: 기존 Blackboard write가 canonical event보다 먼저 실행되고,
     동일한 `ResolvedRecipients`가 양쪽에 사용되며 R은 event를 발행하지 않음
6. PowerShell: `git diff --check`
   - Expected: exit code 0, whitespace error 없음
7. PowerShell: `git status --short`
   - Expected: C05가 만든 변경 파일이 위 exact Owned Paths 안에만 존재;
     기존 dirty 파일은 C05 preflight baseline과 대조

### [사람·PIE]

- [ ] 슬롯 1의 늑대만 선택한 단일 공격에서 그 개체만 `WindRush` 발동
- [ ] 슬롯 2는 `[WindRush, PackHowl]`을 유지하고 `WindRush`만 실행;
      `PackHowl`은 실행되지 않음
- [ ] 쿨타임 중 재명령하면 `WindRush`는 미발동하지만 기본 공격은 실행
- [ ] Team Attack, Down, out-of-range, invalid/self target에서는 `WindRush`
      미발동; 가능한 경우 기존 기본 공격은 유지
- [ ] 발동 1회당 보너스 피해가 정확히 1회만 적용
- [ ] HUD `WIND RUSH — Wolf A/B`와
      `WIND RUSH COOLDOWN — ATTACK CONTINUES`가 정확히 표시되고 해제됨
- [ ] Q/E/R, Follow, FreeHunt, `0` 전체 선택, Tab 선택 유지, Down/Revive가
      회귀하지 않음
- [ ] A02 공통 command gesture와 C05 recipient/command-art 의미가 동시에 작동
- [ ] 재시작 뒤 중복 등록 없음; fresh PIE segment에
      `Blueprint Runtime Error`, `Accessed None`, `Compiler Error` 없음

## Stop Boundary

Step 2의 오너 PIE가 통과하기 전에는 Step 3 Link(F)를 구현하지 않는다. 실패 시
공용 명령 이벤트와 명령기 실행 경계를 먼저 수정하며 데이터 레이어 확장으로 우회하지
않는다.

## Step 0 Evidence — 2026-08-06

- Owner PIE passed selected-only member 1 `E`, member 2 lock-on `Q`, and member
  3 `R`.
- Owner PIE passed `0` all-party lock-on `Q` and `E` for all three members.
- No-target Middle Mouse displayed `NO LOCK-ON TARGET` without a runtime error.
- Member 2 remained the effective `E` recipient after `Tab` paging.

The recipient/selection baseline is sufficient to begin schema authoring. A02
edits the Q/E/R callsites after this evidence, so selected/all-party recipient
checks must run again after A02 and before C05 product wiring. A post-C05
restart/duplicate/error regression remains required by the final DoD; this
evidence does not pre-approve Step 2 or later PIE results.

## Step 1 native schema evidence — 2026-08-07

- D-0031 replaced the blocked User Defined Enum/Struct assets with reflected
  native types while preserving every confirmed enumerator and canonical field.
- Added `UTamerCommandEventLibrary` so Blueprint integration constructs only
  canonical Attack/Enemy and Follow/Trainer events from the already-resolved
  recipient array. FreeHunt has no native builder and therefore cannot emit a
  fake Move event through this API.
- The library rejects empty/invalid/duplicate recipients, enforces exactly one
  recipient for Single scope, and validates Actor/None target consistency.
- UBT attempt 1 completed UHT and linked `TamerRuntime`, then failed linking
  the editor audit because `TamerEditor` lacked its direct `GameplayTags`
  dependency. The machine was also near the UBA memory threshold.
- Added the missing editor-only dependency and limited the retry with
  `-MaxParallelActions=2`. UBT retry exited `0`, `Result: Succeeded`.
- Cache-disabled headless schema audit exited `0`: enum entry counts are
  `4/2/6/2`, `FTamerCommandEvent` has exactly seven fields of the expected
  reflected types, builder mappings are `Attack→Enemy` and `Follow→Trainer`,
  an empty-recipient event is rejected, and
  `TAMER_COMMAND_SCHEMA_SUMMARY Valid=true`.
- Step 1 native schema is automatic-gate complete. Blueprint exposure and all
  runtime behavior remain in the D-0030 consolidated owner QA queue.

## Step 2 native command-art core evidence — 2026-08-07

- D-0032 assigns deterministic slot initialization, eligibility, range,
  cooldown, and output calculation to `UTamerCommandArtComponent`.
- Slot 0 owns WindRush; slot 1 owns WindRush and PackHowl; all other slots own
  no C05 command art. Initialization clears prior state and is deterministic.
- `TryBeginWindRush` requires a valid canonical Attack/Single/Enemy event,
  owner membership, non-Down state, a valid non-self target in range, and an
  expired cooldown. It returns only a data payload; it never launches, damages,
  scales, displays HUD, polls input, or ticks.
- The Triggered payload contains horizontal launch velocity and the provisional
  damage/scale/pulse values. Cooldown returns a separate result and remaining
  time so Blueprint can preserve the base attack while showing feedback.
- Hidden UBT with `-MaxParallelActions=2` exited `0`, `Result: Succeeded`.
  UBA restarted a few actions under host memory pressure but completed without
  a source/compiler error.
- Cache-disabled smoke exited `0` with
  `TAMER_COMMAND_ART_COMPONENT_OK Slot0=true Slot1=true Other=true`; the overall
  schema summary remained `Valid=true`.
- `BP_LearningAI` now owns a `TamerCommandArtComponent` and a compact
  `ReceiveCommandEvent(FTamerCommandEvent)` adapter. Its left-to-right graph
  evaluates the native result, branches on `WasWindRushTriggered`, then calls
  `LaunchCharacter` and the existing damage interface exactly once. Nodes are
  spaced at 280-unit intervals; no nodes overlap.
- Unreal MCP compile with warnings-as-errors and targeted asset save passed.
  `BPC_Party.RegisterMember` now sends the successful `AddUnique` index to
  `InitializeForPartySlot`. `BPC_Command` owns a separate left-to-right
  `DispatchAttackCommand` graph that filters the selected/all-party recipients,
  builds the canonical event from the full party plus selection, and calls the
  receiver only from legacy Attack's switch branch.
- The native selection builder returns exactly one recipient for a direct
  selection and all unique valid recipients for the `-1` team selection. The
  commandlet verifies `Selection=1 Team=2` and the shared predicate.
- Scale/HUD presentation and behavioral checks remain in the D-0030
  consolidated QA queue.
