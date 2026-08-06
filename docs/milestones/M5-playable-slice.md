# M5 — Playable Slice Polish

## Objective

Turn the learning lab into a readable prototype with UI, feedback, tuned combat,
camera behavior, restart flow, and a complete short session.

## Owned paths

- `Unreal/Content/Tamer/**`
- `Unreal/Config/**`

## Steps

1. Add health, command, wave, boss, victory, and defeat UI.
2. Add placeholder hit, death, revive, and command feedback. On Defeat, stop
   already spawned unit AI, play the Trainer death state, and then hide or
   remove the Trainer while preserving the one-shot match-end guard.
3. Tune camera, movement, AI spacing, damage, cooldowns, and wave pacing.
4. Add restart and replay flow.

### Minimum UI contract

- `TXT_Health`: Trainer health as current / maximum.
- `TXT_Command`: current party command (`FreeHunt`, `AttackTarget`, `Follow`).
- `TXT_Wave`: current wave / total waves.
- `VB_Boss` and `PB_BossHealth`: boss-only label and health gauge.
- `TXT_MatchResult`: shared terminal result text, collapsed during play and
  switched to `Victory` or `Defeat` at the terminal-state boundary.

## Definition of Done

- `[human·PIE] D-0022 control gate`: with the normal three-member roster,
  verify selected-only `Q`/`E`/`R`, `0` all-party commands, `Middle Mouse
  Button` lock-on success/failure feedback, and selection-preserving `Tab`
  paging between rows 1–5 and 6–9. Execute section A of the unchecked owner
  checklist in
  [`docs/qa/away-qa-2026-08-02.md`](../qa/away-qa-2026-08-02.md), stop for
  evidence review, and only then continue with its section B waiting list.
- `[human·PIE] M5 regression gate`: after section B passes, execute the
  unchecked section C waiting list
  in [`docs/qa/away-qa-2026-08-02.md`](../qa/away-qa-2026-08-02.md); this includes
  NavMesh visibility, cooldown/Boss/Down-Revive continuity, terminal replay,
  and a clean Output Log.
- `[human·PIE]` Start from the lab entry and play through victory. Expected: a
  complete session requires no editor intervention.
- `[human·PIE]` Replay and intentionally lose. Expected: defeat UI appears and
  restart begins a clean new session.
- `[human·PIE]` Observe commands and combat. Expected: targets, damage, party
  state, and wave state are readable without opening Blueprint debug windows.
- `git status --short -- Unreal/Content/Tamer Unreal/Config` from repository root.
  Expected: only intended project assets/configuration are listed.

## Evidence

M4 completed on 2026-07-30 with owner-verified Victory and Trainer-death
Defeat flows. M5 is ready to start.

On 2026-07-30 Codex connected directly to the local Unreal MCP server and
verified `UMGToolSet`, `ObjectTools`, and `AssetTools`. It then authored and
saved `/Game/Tamer/UI/Widgets/WBP_TamerHUD` with:

- top-left `VB_Status` containing variable widgets `TXT_Health`,
  `TXT_Command`, and `TXT_Wave`;
- top-center variable `VB_Boss` containing `TXT_BossLabel` and variable
  `PB_BossHealth`;
- centered variable `TXT_MatchResult`, defaulted to `Collapsed`.

`UMGToolSet.CompileWidgetBlueprint` returned `true` and
`AssetTools.save_assets` returned `true`. Runtime data wiring and viewport
creation remain the next M5 step.

The follow-up MCP pass added `PB_TrainerHealth`, `TXT_CombatFeedback`, and
callable `SetCommandHUD`, `SetHealthHUD`, `SetWaveHUD`, `SetBossHUD`,
`ShowCombatFeedback`, `HideCombatFeedback`, and `ShowMatchResult` functions.
It also added the typed `BP_Trainer.TamerHUD` reference and a guarded
`ShowCombatFeedback("HIT!")` call on the existing damage path. Both assets
compiled and saved. The current MCP action database cannot construct Unreal's
special `Create Widget` K2 node, so one owner-editor viewport initialization
connection remains before the new combat feedback can be PIE-verified.

The owner supplied that one connection in `BP_Trainer.BeginPlay`. Owner PIE
verified the HUD appears. A first hit test exposed an execution-order defect:
the HUD branch followed the function `Return Node`. Codex reordered the damage
`Sequence` to Defeat check -> HUD feedback -> Return, compiled, and saved
`BP_Trainer`. Owner PIE then verified `HIT!` appears while Trainer health
decreases from its temporary 1000 test value. Runtime HUD creation and
placeholder hit feedback are therefore complete.

The next MCP automatic pass connected the existing widget API to live gameplay
state without replacing the proven combat/wave logic:

- `BP_Trainer.ReceiveTamerDamage` now calls `SetHealthHUD` with the remaining
  health and `RemainingHealth / MaxHealth`.
- `BPC_Command.IssueCommand` uses `Switch on E_TamerCommand` to call
  `SetCommandHUD` and `ShowCombatFeedback` for `FreeHunt`, `AttackTarget`, and
  `Follow`.
- `BP_WaveManager.LoadCurrentWave` calls `SetWaveHUD` with the active Data
  Table row name.
- `BP_EnemyBoss.ReceiveTamerDamage` calls `SetBossHUD` with remaining health
  and `RemainingHealth / MaxHealth`, while preserving the existing phase
  transition.
- `BP_WaveManager` calls `ShowMatchResult("VICTORY")` and
  `ShowMatchResult("DEFEAT")` at the existing terminal boundaries.
- `BP_LearningAI` reports `ALLY DOWN` after its down-state timer is armed and
  `ALLY REVIVED` after AI logic restarts.

`ProgrammaticToolset` then compiled all five modified Blueprints with
`warnings_as_errors: true`, and `AssetTools.save_assets` saved every package.
The automatic portion of M5 HUD/feedback authoring is complete. Runtime
appearance and timing remain a `[human·PIE]` gate; Defeat AI shutdown/Trainer
death presentation, tuning, and restart/replay remain subsequent M5 work.

Owner PIE evidence then showed the authored presentation running together at
the Wave3 terminal state: `Health: 100 / 100`, `Command: FreeHunt`, `Wave3`,
the boss gauge, centered `VICTORY`, and `ALLY REVIVED`. Combined with the
earlier owner-verified `HIT!`, this passes the first runtime HUD/feedback slice.

The next automatic MCP pass completed the placeholder Defeat presentation:

- `BP_WaveManager.EndDefeat` iterates `SpawnedEnemies`, validates each Actor,
  gets and casts its controller to `BP_LearningAIController`, calls
  `Stop Movement`, then calls `Stop Logic` on its Brain Component with reason
  `MatchDefeat`.
- `BP_Trainer.EnterTrainerDefeat` disables Character Movement and Actor
  collision, calls `ShowCombatFeedback("TRAINER DOWN")`, waits 1.5 seconds,
  and calls `Set Actor Hidden In Game(true)`.
- `BP_Trainer.ReceiveTamerDamage` calls `EnterTrainerDefeat` after the existing
  guarded `EndDefeat` call when Trainer health reaches zero.
- `BP_WaveManager` and `BP_Trainer` compiled with
  `warnings_as_errors: true`. PIE was stopped non-interactively so the final
  compile/save could complete, and both assets were saved successfully.

The next gate is `[human·PIE]`: intentionally kill the Trainer and confirm
`DEFEAT` plus `TRAINER DOWN`, immediate enemy movement/attack shutdown, Trainer
hide after about 1.5 seconds, and no subsequent Wave or Victory transition.
A real Trainer death animation remains asset-dependent polish; its insertion
point is before the existing delay.

The first owner Defeat PIE exposed a race that compile inspection could not
prove: a previously scheduled allied revive timer fired after `DEFEAT`,
displayed `ALLY REVIVED`, restarted AI logic, and allowed combat to continue.
Codex corrected both contributing paths through MCP:

- `BP_WaveManager.EndDefeat` now uses
  `Get All Actors Of Class(BP_LearningAI)` instead of the `SpawnedEnemies`
  array, covering level-placed party/hostile Actors as well as wave-spawned
  enemies.
- `BP_LearningAI.ReviveFromDown` gets the level `BP_WaveManager`, reads
  `bMatchEnded`, and only executes the existing restore/reposition/restart
  chain when `NOT bMatchEnded` is true.
- Both Blueprints compiled with `warnings_as_errors: true` and were saved by
  targeted package paths after the active PIE session was stopped.

Owner PIE re-verification remains required. Expected: normal in-match revive
still works, but after Trainer Defeat there is no `ALLY REVIVED`, no resumed
movement/attack, and no attack log continuing beyond already in-flight work.

Owner PIE re-verification passed: after `DEFEAT`, `ALLY REVIVED` no longer
appears and all AI remain stopped. The corrected Defeat presentation slice is
complete. The same evidence screenshot exposed a separate startup-order
warning in `LoadCurrentWave` when `TamerHUD` has not yet been created; this is
the next M5 hardening item.

Codex then hardened that startup path through MCP. `LoadCurrentWave` keeps its
existing wave-row load and count assignments unchanged, but its terminal
`SetWaveHUD` call now runs only from the `Is Valid` output of an executable
`Is Valid(TamerHUD)` macro. The `Is Not Valid` output intentionally terminates,
because this UI call has no downstream gameplay execution. `BP_WaveManager`
compiled with `warnings_as_errors: true` and targeted asset save returned
success. Owner PIE verification passed: there is no `TamerHUD None` error and
Wave1 spawns/starts normally.

Restart/replay was then authored through MCP. `BP_Trainer.EventGraph` now
handles `Enter`, finds the level-placed `BP_WaveManager`, reads
`bMatchEnded`, and only on True calls `Open Level (by Object Reference)` for
`/Game/Tamer/maps/L_TamerLab`. The two `ShowMatchResult` calls now display
`VICTORY - PRESS ENTER TO RESTART` and
`DEFEAT - PRESS ENTER TO RESTART`. `BP_Trainer` and `BP_WaveManager` both
compiled with warnings treated as errors, and targeted asset save returned
success. Owner PIE verification remains: Enter must do nothing during an
active match, restart after a terminal result, and begin a clean Wave1 session
without stale HUD/result state or runtime errors.

## Entry Shell Expansion — 2026-07-30

The owner requested the next prototype slice from application start through
combat entry. The connected Notion flow/UI pages were used as the contract:
engine-default splash, loading/press-any-key, main menu, then combat.

Direct Unreal MCP authoring produced and saved:

- `/Game/Tamer/UI/Widgets/WBP_Loading`
  - project title, loading-complete label, and `PRESS ANY KEY / CLICK`
  - Continue click creates/adds `WBP_MainMenu` and removes the loading widget
- `/Game/Tamer/UI/Widgets/WBP_MainMenu`
  - `GAME START`, disabled Setting/Option placeholders, and `EXIT`
  - Game Start opens `/Game/Tamer/maps/L_TamerLab`
  - Exit calls `Quit Game`
- `/Game/Tamer/UI/Entry/BP_EntryUIManager`
  - BeginPlay creates and adds `WBP_Loading`
- `/Game/Tamer/UI/Entry/BP_EntryPlayerController`
  - mouse cursor and click/hover events enabled
- `/Game/Tamer/UI/Entry/BP_EntryGameMode`
  - entry PlayerController assigned; gameplay pawn/HUD disabled
- `/Game/Tamer/maps/L_TamerEntry`
  - duplicated and cleaned as the isolated entry map
  - combat-only Wave Manager, spawn points, AI, PlayerStart, and NavMesh
    actors removed
  - `BP_EntryGameMode` assigned and one `BP_EntryUIManager` placed

All authored widget and Blueprint assets compiled successfully with warnings
treated as errors and targeted save returned success. After the owner saved
the open combat map, connected automation loaded and cleaned `L_TamerEntry`,
assigned its entry GameMode, placed the UI manager, and saved the level.
`DefaultEngine.ini` now selects `L_TamerEntry` for both `EditorStartupMap` and
`GameDefaultMap`. Automated PIE launched the entry world with
`BP_EntryGameMode_C`, and the log later recorded travel to the combat world's
`BP_TamerGameMode_C`. The remaining gate is human-visible PIE verification of
Loading → Main Menu → Game Start → Wave1.

## Green UI Order — 2026-07-30

`docs/orders/order-M5-ui.md`의 🟢 범위를 기존 HUD를 폐기하지 않고
직접 확장했다.

- `/Game/Tamer/UI/Widgets/WBP_PartySlot`
  - 이름, HP, 속성, Down/Revive 상태, 선택 강조를 받는
    `SetPartySlotData` 구현
- `/Game/Tamer/UI/Widgets/WBP_BossBar`
  - 보스 이름, Phase, HP를 받는 `SetBossData` 구현
- `/Game/Tamer/UI/Widgets/WBP_Result`
  - Victory/Defeat와 `PRESS ENTER TO RESTART`를 표시하는 `ShowResult` 구현
- `/Game/Tamer/UI/Widgets/WBP_TamerHUD`
  - `PartySlot_1`~`PartySlot_7`
  - `BTN_Skill1`, `BTN_Skill2`와 각 쿨다운 Progress Bar
  - `WBP_BossBarPanel`, `WBP_ResultPanel`
  - 기존 `SetBossHUD`/`ShowMatchResult`를 새 패널로 라우팅
  - `SetSkillCooldownHUD` 구현
- `/Game/Tamer/Party/BPC_Party`
  - `MaxPartySize`를 7로 변경

> Superseded by D-0022 (2026-08-02): the historical seven-slot description is
> retained as evidence; the current control gate uses `PartySlot_1` through
> `PartySlot_9` and the five-row paging contract below.

MCP `compile_blueprint(warnings_as_errors=true)`가 위 네 위젯과
`BPC_Party`에서 오류 없이 끝났고 `save_assets`는 `true`를 반환했다.
`GetWidgetDescription`은 HUD에 정확히 7개의 PartySlot과 Skill/Boss/Result
패널이 존재하며 새 Boss/Result 패널이 기본 `Collapsed`임을 확인했다.

아직 완료로 판정하지 않는 항목:

- `PartyMembers`의 실제 이름/HP/Down/Revive 값을 공급하는
  `RefreshPartyHUD` 런타임 호출은 구현·컴파일·저장 완료. owner PIE에서
  세 슬롯과 HP/상태 갱신을 확인해야 완료 판정한다. 속성은 MonsterID
  데이터 연결 전까지 `Neutral` 임시값이다.
- 현재 프로젝트에 없는 선택 상태의 생성 및 선택 강조 연결
- 실제 Skill 1/2 실행 및 쿨다운 소비 상태의 생성/연결
- 현재 두 인자뿐인 기존 `SetBossHUD` 계약에 Boss Phase 소스를 추가 연결
- 위 네 항목의 owner PIE 확인

## Party Roster Repair — 2026-07-30

The latest PIE evidence repeatedly logged `[BPC_Party] 1 → 1`; the actual
roster stopped at one entry while runtime Allied monsters were absent. This is a
gameplay-data regression, not a widget-display issue.

`BP_LearningAI.ReceiveBeginPlay` now checks `TeamType` and only the Allied
output resolves Player 0 as `BP_Trainer`, gets its `BPC_Party`, and calls
`RegisterMember(self)`. Hostile and Neutral actors do not enter the roster.
`BP_LearningAI` and `BPC_Party` compile with warnings treated as errors and
targeted save returned success.

The follow-up scene inspection found the concrete remaining cause:
`L_TamerLab` contained only one level-placed Allied `BP_LearningAI`. Two more
instances were added at separate nearby locations, both were explicitly set to
`TeamType=Allied`, and the map was saved. A standard PIE rerun now records the
latest `[BPC_Party] 3` and no `Blueprint Runtime Error`, `Accessed None`, or
`Compiler Error`. Owner PIE must still visually prove that all three real
Actors exist and respond to the party command before party-slot runtime binding
is accepted.

## Party Live HUD Binding — 2026-07-31

Owner PIE와 첨부 로그에서 실제 Allied 세 마리, 명령 반응, 반복
`[BPC_Party] 3`, 런타임 오류 없음이 확인됐다. 이후 Unreal MCP로
`WBP_TamerHUD.RefreshPartyHUD`를 작성했다.

- 최대 7개 `PartySlot`을 먼저 `Collapsed` 처리한다.

> Superseded by D-0022 (2026-08-02): this is historical implementation
> evidence; the current HUD control contract has nine slots.
- `BP_Trainer.BPC_Party.PartyMembers`를 순회한다.
- 각 로스터 순서에 실제 Actor 표시명, `CurrentHealth / MaxHealth`,
  `IsDown` 기반 `ACTIVE`/`DOWN`을 공급하고 해당 슬롯만 `Visible` 처리한다.
- `Event Tick`을 `RefreshPartyHUD`에 직접 연결했다.
- `compile_blueprint(warnings_as_errors=true)`와 targeted `save_assets`가
  성공했다.

Owner PIE에서 세 슬롯의 실제 이름/HP, Down 시 흐려짐, Revive 시 밝기
복귀가 확인됐다.

## Party Selection State — 2026-07-31

Unreal MCP로 선택 상태의 자동 작성 범위를 완료했다.

- `BP_Trainer.SelectedPartyIndex`와 숫자키 1/2/3 → 값 0/1/2 setter를 추가했다.
- `WBP_TamerHUD.SelectedPartyIndex`와 공개 함수
  `SetSelectedPartyIndexFromTrainer(NewSelectedIndex)`를 추가했다.
- `RefreshPartyHUD`가 매 갱신마다 세 슬롯 배율을 1.0으로 초기화하고,
  선택 인덱스의 슬롯만 1.08로 확대하도록 연결했다.
- 두 Blueprint 모두 warnings-as-errors 컴파일과 targeted save를 통과했다.

MCP의 교차 Blueprint 호출 노드 생성 제한 때문에 마지막 에디터 작업은
`BP_Trainer`의 세 숫자키 체인에서 HUD 공개 함수를 각각 0/1/2로 호출하는
연결이다. 그 뒤 owner PIE로 선택 강조와 기존 Down/Revive 표시의 공존을
확인한다.

Owner PIE에서 숫자키 1/2/3 선택 강조가 확인되어 선택 상태 게이트를
통과했다.

## Skill Cooldown Foundation — 2026-07-31

Unreal MCP로 반복 가능한 기반 작업을 완료했다.

- `WBP_TamerHUD.SetSkillCooldownHUD`의 Function Entry 실행 핀을 Skill 1
  `Set Percent`에 연결하고 이어 Skill 2 `Set Percent`로 체인화했다.
- `BP_Trainer`에 Skill 1/2의 Duration/Remaining Float 네 개를 추가했다.
- CDO 기본값은 Skill 1 = 5초/0초, Skill 2 = 8초/0초로 확인했다.
- 두 Blueprint를 컴파일했으며 Widget Blueprint compile은 성공했다.

다음 사람·PIE 게이트는 Skill 1이다. LMB 최초 입력에서만 5초를 소비하고,
Tick에서 0까지 감소하며, `Remaining / Duration`이 HUD에 전달되어 바가
가득 찬 상태에서 비워져야 한다. 쿨다운 중 반복 LMB는 시간을 다시
5초로 올리지 않아야 한다. Skill 1 통과 뒤 같은 패턴을 Skill 2에
복제한다.

## Deferred-QA Automatic Pass — 2026-08-01

The owner confirmed Skill 1 before leaving the editor, then requested that all
human PIE/game-feel checks be queued while supported automatic work continued
(TD-005).

- `BP_Trainer` now applies the verified guarded consume/countdown/HUD pattern
  to RMB Skill 2 with an eight-second duration.
- `WBP_TamerHUD.SetBossHUD` now accepts phase text; `BP_EnemyBoss` converts its
  live `BossPhase` enum and supplies it, replacing the hard-coded HUD phase.
- Direct party selection is extended through keys 1–7, mapping to indices
  0–6 and calling `SetSelectedPartyIndexFromTrainer`. Every direct key first
  checks `PartyMembers IsValidIndex`; an unoccupied slot terminates without
  changing the effective selection.
- `BP_Trainer`, `BP_EnemyBoss`, and `WBP_TamerHUD` passed connected MCP
  `compile_blueprint(warnings_as_errors=true)` and targeted saves.
- `Tab` now increments `SelectedPartyIndex`, wraps it by
  `Max(PartyMembers.Length, 1)`, writes the result, and updates the HUD. This
  avoids both empty-slot cycling and divide-by-zero without the localized
  comparison node that blocked the first MCP DSL attempt. Static connections,
  warnings-as-errors compile, and targeted save pass. Keys 8/9 are not authored
  because the active party/HUD contract has seven slots despite the older
  order's `1~9` wording.

> Superseded by D-0022 (2026-08-02): keys 8/9 and the nine-slot contract were
> subsequently authored; see the current control-pass evidence below.
- Required owner runtime evidence is centralized in
  `docs/qa/M5-deferred-qa-2026-08-01.md`. None of these deferred checks are
  counted as passed, so M5 remains in progress.

### Capacity contract revision — 2026-08-01

- D-0021 supersedes the seven-slot implementation as the target contract:
  unlocked party cost capacity starts at 3 and grows through future meta
  currency upgrades to a hard cap of 9.
- The existing seven slots and keys 1–7 remain valid transitional evidence,
  not the completed target. Slots/keys 8–9, locked-slot presentation, summed
  monster-cost validation, and the nine-slot PIE gate remain open.
- Capacity progression belongs to R2. M5 may prepare nine HUD/input positions,
  but must not unlock all nine at run start or replace the default capacity 3.

## D-0022 Control Pass — 2026-08-02

- `WBP_TamerHUD` now owns `PartySlot_1` through `PartySlot_9` and
  `TogglePartyPage`. `Tab` switches rows 1–5 and 6–9 while preserving the
  selected party index.
- `BP_Trainer` provides guarded direct keys 1–9 and the separate `0` all-party
  action (`SelectedPartyIndex = -1`). Empty direct slots do not replace the
  active selection.
- Middle Mouse reruns `FindCommandTestTarget`, validates the result, and shows
  `LOCK-ON TARGET` or `NO LOCK-ON TARGET`; Q continues to issue
  `AttackTarget` with that refreshed `CommandTestTarget`.
- `BPC_Command.IssueCommand` filters its party loop with
  `(SelectedPartyIndex == -1) OR (SelectedPartyIndex == ArrayIndex)`, so Q/E/R
  affect only the selected member unless all-party mode is active.
- `BP_Trainer`, `BPC_Command`, and `WBP_TamerHUD` passed warnings-as-errors MCP
  compilation and targeted save. Runtime recipient behavior and Tab paging are
  the next `[human·PIE]` gate; M5 remains in progress.

## D-0022 Owner PIE Evidence — 2026-08-06

- Section A passed. The owner-submitted screen shows three live party rows and
  `COMMAND: Follow`; the owner confirmed members 2 and 3 continued their prior
  behavior while the selected member followed.
- B-1 also passed: the owner completed the selected-member lock-on/Q procedure
  without reporting a failure.
- B-2 passed from the submitted `3` → `R` result screen, which shows three party
  rows and `COMMAND: FreeHunt`.
- B-3 passed: the submitted screen shows three party rows and
  `COMMAND: AttackTarget`, and the owner confirmed all three members attacked
  the same target.
- These results close A through B-3. B-4 all-party Follow is the next
  verification-sized owner gate; B-5 and C remain open.
