# Session Handoff

## Current State

- Day 16 T01 Tripo Bridge is implemented as a local-only Art tooling slice.
  Tripo Studio/manual GLBs and the existing OpenAPI adapter now converge on a
  manifest-backed, SHA-256-addressed quarantine → intermediate → Unreal import
  staging contract. Structural/budget/license gates protect promotion, target
  paths are restricted to `/Game/Tamer/**`, and `.uasset` is never written.
  Direct API calls fail closed without `--approve-paid`; six offline/localhost
  mock tests, dry-run, syntax, byte-identity, ignore, whitespace, and existing
  asset-pipeline QA gates pass. No real Tripo task, credit, account, remote, or
  product asset mutation occurred. Actual candidate import/visual PIE remains a
  per-asset human gate. Product cursor remains unchanged.

- Continuity correction for exact base `81a0674`: that commit did contain seven SlimeGreen `.uasset`/`.umap` product packages and one candidate input PNG. It did not contain a source GLB, candidate manifest/handoff, task/download reference, prompt, timestamp/model, cost/credit record, or reviewed license/plan. The remediation successor removes those eight files, forbids reliance on the opaque packages, and records their exact rejected hashes in `docs/assets/slimegreen-tripo-quarantine-81a0674.md`. Editor load/cook and rendered visual acceptance remain unperformed human-owner gates for any future, fully sourced candidate.

- Day 15 R1 route/visibility correction is implemented on local `main` as an
  uncommitted candidate. The Trainer invisibility report was not a missing mesh
  or animation asset: `BP_TamerGameMode` spawns `BP_Trainer`, but neither the
  pawn nor `L_TamerLab` had a gameplay camera. The idempotent presentation
  bootstrap now saves one third-person `TamerCameraBoom` and one
  `TamerFollowCamera`; repeat bootstrap reports `TrainerChanged=false`.
  Route rows use predecessor topology, non-adjacent crossings audit to zero,
  reachable lines/readability/input focus are strengthened, and Rest keeps its
  success summary visible. The persistent Lab shell now rebuilds distinct
  node-specific collision-free arena dressing without destroying the
  level-placed party or WaveManager. Cold UBT and presentation, animation,
  run, command, and scoped Blueprint gates pass. D-0030 visible PIE remains
  open; literal streamed zone maps remain after party snapshot/restore.

- Day 15 Q01 automatic presentation integration is at `dcdee55`. A shared
  `UTamerAudioProfile` and no-Tick `UTamerAudioComponent` are assigned exactly
  once to both Trainer and LearningAI through an idempotent headless editor
  commandlet; grounded travel drives distance cadence and existing successful
  action seams drive one-shots. Episode 1 now switches deterministic
  Grass/Fire/Water/Boss transient dressing at world BeginPlay with no collision,
  overlaps, navigation influence, Tick, or map mutation. The route screen uses
  a shared style DataAsset with persistent brushes, GC protection, gold
  completed edges, accepted-route feedback, and procedural fallback. Selected
  SFX, VRS environment, LUT Variety, and four UI textures are committed and
  covered by explicit cook roots. Root verification passes UBT,
  presentation/run/command audits, and scoped Blueprint compilation with zero
  Blueprint errors/warnings/failed loads; all implementation reviews are
  `APPROVE`. The environment follow-up owns exactly one 0.18-volume ambience
  loop for each theme and one exterior Grass `NS_leaf`. Four project-owned
  looping cues compensate for immutable vendor Waves whose loop flags are
  false; the FreeParticle pack is now adopted and included in the clean gate.
  Raw Glow/Star remain unbound because finite pause-safe lifecycle is unproven.
  D-0030 keeps audible/visible PIE and inaccessible Claude-share parity open,
  so Q01 is not marked complete.

- A02 working-animation recovery is implemented at `b2f5717` under D-0036.
  The assigned `ABP_Trainer160` was not a locomotion implementation: its
  AnimGraph had only an unconnected Output Pose, its event nodes were
  unconnected, and it had no variables. Unreal MCP-created AnimGraph nodes were
  transient and disappeared after compile/save, so the working path now uses
  the reusable Profile/Driver through event-driven `AnimationSingleNode`
  playback. Idle/Move switch from `ACharacter::OnCharacterMovementUpdated`;
  Q/E/R, accepted Skill1/2, nonlethal Hit, and terminal Death are persistently
  wired to `Play*` calls without changing gameplay branches. Both affected
  Blueprints compile warnings-as-errors and targeted save succeeds; final
  read-only review is `APPROVE - no findings`. Owner-triggered Live Coding at
  18:22 KST then compiled and re-instanced the native change successfully:
  `1 package changed`, `1 class changed`, `29 functions remapped`, followed by
  `Live coding succeeded`. A02 is now Editor compile-clean. The accompanying
  data-type packaging warning keeps a cold UBT/package gate as later release
  compatibility work; human animation PIE remains open under D-0030.

- TD-007 expired at 2026-08-07 18:00 KST. The animation repair started at
  17:50 and completed as its permitted in-flight unit; new work returns to the
  recorded M5 → R1 dependency order. Active directives are now TD-001,
  TD-003, TD-004, and TD-008.

- R1-Q1 route presentation compatibility is integrated at candidate `4f3cefe`:
  NodeId coordinate special cases are gone; depth/ID-sorted layout grows for
  new IDs and sparse depths with shared line/button geometry. Reachable/event
  actions receive deterministic Slate focus, and GameInstance/world cleanup
  no longer leaves stale widgets or overwrites foreign input modes. UBT,
  dynamic/no-overlap/sparse-depth route audits, all existing route flows, full
  Blueprint compile, and final read-only review pass. D-0030 keeps the two
  16:9/input/travel PIE observations open.

- D-0035 is the permanent quality-cycle rule: every quality slice now includes
  compatibility closure for existing Blueprint/native contracts, input,
  supported layouts, saved/runtime state, and data-driven content growth, with
  runnable evidence and deferred human-only checks kept explicit.

- 2026-08-07 route-map/animation repair: R1's native choice list is now a
  temporary 9-node/11-edge bottom-to-top expedition map with deterministic
  ordering, dotted locked/reachable/completed connections, non-overlapping
  node hit boxes, and 16:9 scale-to-fit presentation. The animation packages
  were not damaged; cache-disabled evidence isolated `BP_Trainer.Mesh` having
  `AnimClass=None`. `ABP_Trainer160_C` is assigned again. UBT, route shape and
  all route/event smokes, the 8-sequence/wiring audit, targeted Blueprint
  compiles, and whole-project Blueprint compilation pass. Visual map/input and
  actual runtime animation observation remain in the D-0030 consolidated PIE
  queue.

- D-0034 expands the approximately ten-minute arena into a short expedition
  while retaining the existing three combat waves: Grass start → selectable
  Fire/Water route → Shrine/Treasure/Rest/Augment → Toto lore → Toto boss.
  `UTamerRunSubsystem` owns explicit run state, the native run screen pauses
  between waves, and `BP_WaveManager` has one wave-clear bridge call. Native
  DataTables import all 30 monsters and five zones from the canonical CSVs;
  spawned enemy Blueprints receive the current zone identity, role scale, and
  movement speed. UBT, import, route/event smoke, targeted Blueprint compile,
  and whole-project Blueprint compile pass. Capture and consolidated human PIE
  remain open.

- D-0030 permanently batches human Editor/PIE QA for later consolidated owner
  review. Automated implementation/compile/evidence continues without stopping
  at each human check, but deferred checks remain open and cannot complete a
  milestone or unlock a semantically dependent path by assumption.

- C05 Step 1 is no longer blocked on manual schema assets. D-0031 makes the
  four canonical enums and seven-field command event native reflected types.
  `UTamerCommandEventLibrary` supplies Attack/Follow builders and invariant
  validation. Hidden UBT and the reflection commandlet pass; exact summary is
  `TAMER_COMMAND_SCHEMA_SUMMARY Valid=true`. Next is deciding whether Step 2
  WindRush execution also moves into a reusable native component or remains
  Blueprint-owned with only the schema native.

- D-0032 resolves that Step 2 boundary in favor of a reusable native
  `UTamerCommandArtComponent`. It owns Wolf A/B art lists and WindRush
  condition/range/cooldown/payload calculation without Tick, input, movement,
  damage, Scale, or HUD side effects. UBT and the slot initialization smoke
  pass. `BP_LearningAI` has the component plus a compact
  `ReceiveCommandEvent` adapter that applies launch and one damage-interface
  message only after native success. Party registration now passes its actual
  AddUnique index into the component, and legacy Attack calls an isolated
  canonical dispatch function. Scale/HUD presentation and deferred QA remain.

- 2026-08-07 animation recovery: after the owner reported blank previews, the
  eight pre-Jump Trainer animation/AnimBlueprint packages were restored exactly
  from known-good `931f97d`; Jump, BP_Trainer, and systemization source remain.
  All restored hashes match, hidden UBT passes, and a cache-disabled audit
  loads eight sequences with `SK_Trainer160_Visual_Skeleton`, 41 tracks each,
  nonzero frames/durations, `Failed=0`. Owner visual preview/PIE remains open.

- 2026-08-07 S01 systemization pass: temporary A02 demo behavior has been
  replaced with a reusable `UTamerAnimationProfile`, explicit event-driven
  driver calls, and an idempotent bootstrap that never scans/ticks. The
  read-only animation audit moved out of `TamerRuntime` into editor-only
  `TamerEditor` and now accepts a recursive `-Root=/Game/...` input. Hidden
  `UnrealEditor Win64 Development` UBT is compile-clean (`exit 0`, both module
  DLLs linked). Headless smoke audited eight Trainer animations with
  `Audited=8 Failed=0` (`exit 0`). S01 is stopped before Data Asset creation,
  Blueprint configuration, Editor preview, and PIE. Exact evidence and the
  one recorded include-fix loop are in `docs/milestones/S01-systemization.md`.

- 2026-08-07 A02 native-source reconciliation (읽기 전용 문서화 pass, KST 03:xx 기준
  TD-007은 아직 만료 전): `Unreal/Source/TamerRuntime`의
  `TamerAnimationDriverComponent`/`TamerAnimationBootstrapSubsystem`을 명시적
  `BlueprintCallable` event-driven API로 정리했다 — raw input/health/collision/
  reflection/world scan, `Tick`, `SetAnimationMode`, `PlayAnimation` 제거, `DefaultSlot`
  dynamic montage와 defeat terminal guard 채택. Focused 금지-패턴 `rg` 0건,
  `git diff --check` exit 0, GPT UE5.8 헤더 read-only review findings 0건으로
  native source 정합성은 통과했다. 첫 `Build.bat UnrealEditor Win64 Development
  -Project=C:\develop\project_tamer\Unreal\Unreal.uproject -WaitMutex`는 Windows SDK
  `10.0.19041.0`을 찾지 못해 제품 컴파일 이전 단계에서 exit `6`으로 종료했다(이
  실패 기록은 그대로 보존한다). **이후 재시도한 동일 명령은 exit `0`으로
  성공했다**: stdout `C:\Users\user\AppData\Local\Temp\tamer-a02-ubt-20260807.out.log`,
  stderr 없음, MSVC `14.44.35228`/Windows SDK `10.0.26100.0` 툴체인으로
  `TamerRuntime.cpp` 등 4개 소스 compile과 `UnrealEditor-TamerRuntime.lib`/`.dll`
  link까지 `Result: Succeeded`, 81.05초. GPT read-only review는 산출
  `UnrealEditor-TamerRuntime.dll`과 lib/PDB/module 메타데이터를 확인해 findings
  0건이었다(로그의 `[Upgrade]` 메시지는 `BuildSettingsVersion` 호환 안내이지
  컴파일 에러가 아니다). **따라서 C++ 컴파일 자체는 이제 증명됐다.** 다만 module
  load, reflected Blueprint 노드 노출, ABP/BP 배선, Blueprint compile/save,
  Editor preview, PIE는 아직 어느 것도 증명되지 않았으므로 A02는 `IN PROGRESS`를
  유지하며 milestone 완료를 주장하지 않는다. 상세 근거는
  `docs/milestones/A02-trainer-current-feature-animation.md`의 Progress Log와
  `docs/devlog/day-14-2026-08-07.md`에 있다.

- Local dispatch commit `922f414` was reconciled into main as planning-only R1
  evidence. The retained additions are `docs/design/R1.md`,
  `docs/milestones/R1-run-loop.md`, D-0026, and TD-007/TD-008. No Unreal
  product asset or compile result came from that dispatch cycle. Main's current
  C05 Step 1 cursor remains authoritative; R1 stays `PLANNED` and blocked from
  dependent product authoring until the human Enum/Struct schema gate is saved.

- Development started on 2026-07-22 for all planned milestones.
- UE 5.8 Blueprint project exists at `Unreal/Unreal.uproject`; per D-0009 it had
  no C++ `Source/` module by design. D-0027 (2026-08-07) narrowly supersedes this
  for one case: `Unreal/Source/TamerRuntime/**` is now permitted as A02's native
  animation driver when Blueprint/AnimGraph automation is brittle, with Blueprint
  kept as a thin configuration/call layer and the normal owner PIE check still
  required. This does not reopen C++ elsewhere in the project.
- Direction is Blueprint-first and Behavior-Tree-learning-first (D-0009).
- Owner PIE confirmation (2026-07-23): the detect→chase→melee-attack loop runs
  in PIE, so M1 and M2 are owner-verified DONE. Development has reached the M3
  barrier (party composition built). The earlier M0-stage handoff was stale.
- M0 is functionally DONE with one non-blocking residual hardening item: the current
  `L_TamerLab.umap` is 46,799 bytes and the 2026-07-23 editor log records three
  clean map checks plus three PIE sessions, but PIE still reports no
  `RecastNavMesh` instance — add/size a `NavMeshBoundsVolume` so chase MoveTo
  stays reliable. M3-4C movement PIE subsequently passed, so this remains a
  hardening check rather than a current blocker.
- The owner created at least 17 Tamer assets through Blueprint-first work:
  - M1 foundation: learning AI pawn/controller, Blackboard, Behavior Tree, and
    find-player service.
  - M2 foundation: team enum/interface, damage interface, health component,
    attack task, and Tamer game mode.
  - M3 foundation: command enum, trainer Blueprint, party component, and
    command component; M3-4C added `BTT_ReturnToFreeHunt`.
- An earlier PIE run emitted `[BPC_Party] 1`, `2`, and `3`, proving three
  party entries were once registered. The latest revive-build run emits only
  `[BPC_Party] 1`, so that older evidence does not satisfy the current
  three-member/non-duplication gate.
- `BPC_Party` contains actor discovery/registration but no SpawnActor path.
  The party members are level-placed `BP_LearningAI` actors registered at
  BeginPlay; guidance must not describe them as runtime-spawned.
- `BPC_Command` produced missing Blackboard `Key Name` compiler errors during
  intermediate compiles at 00:52-00:53 KST. Later compiles at 00:54, 00:55,
  and 00:57 emitted no further compiler-error lines, and the asset was finally
  saved at 00:59:10.
- Evidence-backed flow cursor: **M0–M4 are complete; M5 HUD/feedback and the
  corrected Defeat shutdown/death-placeholder pass are owner-PIE-visible**.
  `E_TamerCommand`, Blackboard
  `CommandState`/`CommandTarget`, party registration, and
  `BPC_Command.IssueCommand(NewCommand, NewTarget)` exist. The saved
  screenshots show the party loop, controller/Blackboard access, and enum/object
  writes. Supplemental 4B runtime validation was explicitly waived only for
  that transition; it did not waive the later M3-4C runtime checks, which now
  pass.
- 2026-07-31 R1 preparation completed the Blueprint data-layer foundation
  alongside the still-active M5 work: `E_Role`, `S_MonsterRow.Role`,
  `S_SynergyRow`, and `DT_Synergy` now exist. MCP checked
  `DT_Monster 21/21`, `DT_Skill 12/12`, `DT_Augment 15/15`, and
  `DT_Synergy 8/8` against the CSV sources with zero mismatches. A fresh
  `L_TamerLab` Simulate session logged both `DATA_MONSTER_OK` and
  `DATA_SKILL_OK` after the schema change. `MON_TOTO` is now the separate
  Grass/Melee Episode 1 boss row; `MON_20` remains the Neutral/Control final
  boss.
- M3-4C authored evidence: `BTS_FindPlayer` owns the command-key switch,
  interface-based opposite-team/radius target search, and stale-key cleanup;
  `BT_LearningAI` owns exclusive Follow, AttackTarget, and FreeHunt branches;
  `BTT_ReturnToFreeHunt` handles Follow completion; and `BP_Trainer` invokes
  Q/E/R commands.
- M3-4C owner PIE/debugger evidence (2026-07-24): E reaches all three allies;
  FreeHunt acquires/attacks the hostile; arriving at the trainer resumes
  FreeHunt without R; Q interrupts Follow for all three allies; and target
  death leaves `TargetActor=None`, `CommandTarget=None`, and
  `CommandState=FreeHunt`. The fallback `Wait` is expected when no hostile
  remains. **M3-4C is complete.**
- Daily continuity is recorded in `docs/devlog/`; Day 7 records the M4 enemy,
  boss, and wave implementation through owner-verified Victory. Day 8 starts
  with the authored match-end guard and the remaining Trainer-death Defeat
  connection.
- Active directive TD-001: stop only dependent paths at incomplete owner
  editor/PIE work; continue independent required preparation.
- Active directive TD-003 remains conditional: if same-team/self targeting
  recurs, resume the deferred `BTS_FindPlayer` diagnostic. TD-005 expired on
  2026-08-02, so owner PIE handoffs again follow D-0012.
- TD-002 expired when the owner returned from travel; Unreal work is no longer
  paused by that temporary directive.
- D-0015 defers the enemy-Trainer king-capture idea until after the M5
  playable prototype. It does not change the active M3 scope.
- A01 rigged visual preparation is authored and compile-saved. The corrected
  `/Game/Tamer/Characters/Trainer/SK_Trainer160_Visual` is about 159.24 cm,
  has 41 bones and 62 sections, and has two source Animation Sequences. Its
  62 Materials each reference BaseColor/Normal/RM Texture2D assets (186 total).
  `BP_Trainer.Mesh` uses the corrected visual; the incompatible mannequin
  `Anim Class` alone is cleared for this visual-only preview. The owner approved
  deletion of the five persisted wrong-unit first-import assets; Unreal asset
  deletion succeeded and independent review found no remaining reference/file.
  Owner PIE confirms the corrected character is visible at an acceptable size,
  sits near the ground, and moves. A01 is DONE. It remains in T-pose because
  animation hookup/retargeting is intentionally deferred.

## Next Product Action

- **2026-08-07 정정 (같은 날 추가 갱신):** 아래 2026-08-06 항목의 "active
  order는 C05 Step 1"이라는 서술은 A02 native-source 정합화가 진행되기 전
  기준이었다. A02는 여전히 `IN PROGRESS`다. UBT clean compile은 재시도 끝에
  exit `0`으로 성공했지만(SDK `10.0.26100.0`), module load, reflected
  Blueprint 노드 노출, ABP/BP 배선, Blueprint compile, owner Editor
  preview/PIE 중 어느 것도 아직 증명되지 않았으므로 실제 다음 게이트는 여전히
  A02 완료다: Unreal Editor에서 `TamerRuntime` 모듈 로드/native 노드 노출 확인
  → 얇은 BP event-call 배선 → Blueprint compile → owner Editor preview/PIE.
  C05는 A02 이후이며, 사람이 저장해야 하는 canonical Enum/Struct schema asset
  부재로 여전히 막혀 있다. R1도 그 자체의 human schema gate에 여전히 막혀
  있다. TD-007(2026-08-06 발행, R1이 M5 잔여 owner PIE 게이트보다 먼저 진행될
  수 있도록 허용)은 2026-08-07 18:00 KST에 만료 예정이며 이 시점에는 아직
  만료되지 않았다.

- A01 side path is complete. The next separate animation cycle must first
  identify the two generic source clips, then choose source-rig AnimBP hookup
  versus retargeting and obtain any missing locomotion/command clips.

- 2026-08-06 owner PIE passed the M5/D-0022 selected/all-party recipient and
  selection-preserving paging baseline. The active order is now **C05 Step 1
  common command event → C05 Step 2 two fixed wolf instances and
  WindRush → owner PIE → resume the broad R1 data-layer track**. Notion
  connection was re-verified against 「전투 시스템 v0.5」 and its schema
  appendix. The canonical event uses `RecipientScope(Single/Team)`, a
  `Recipients` array, `CommandTargetType`, Actor/Position target fields, and
  `ContextTags`; `Issuer`/`CommandSequence` are optional implementation
  metadata rather than canonical design fields.

- M0–M4 are complete. Continue M5:
  1. HUD creation, `HIT!`, health/command/wave/boss presentation, `VICTORY`,
     and `ALLY REVIVED` are owner-PIE-visible. Defeat now stops the controllers
     and Behavior Trees of every `BP_LearningAI`, including level-placed and
     wave-spawned Actors. `ReviveFromDown` now aborts when
     `BP_WaveManager.bMatchEnded` is true, preventing its latent timer from
     restarting AI after Defeat. Trainer death disables movement and collision,
     displays `TRAINER DOWN`, and hides the Trainer after 1.5 seconds. Owner PIE
     confirms no post-Defeat revive and all AI remain stopped.
  2. `LoadCurrentWave` now guards its terminal `SetWaveHUD` call with the
     executable `Is Valid(TamerHUD)` macro, preventing the startup-order
     `TamerHUD None` access without changing wave loading or spawning. The
     Blueprint compiled with warnings treated as errors and was saved. Owner
     PIE confirmed the warning is gone and Wave1 still starts.
  3. Restart/replay is authored: after `bMatchEnded`, pressing `Enter` from
     `BP_Trainer` reopens `/Game/Tamer/maps/L_TamerLab`; Victory and Defeat
     result text now includes `PRESS ENTER TO RESTART`. Both affected
     Blueprints compile with warnings treated as errors and are saved. Owner
     PIE verified both terminal results, Enter restart, clean session reset,
     and no stale result/error. A real
     Trainer death animation remains an asset-dependent polish hook before the
     existing 1.5-second delay.
  4. Notion flow/UI pages were cross-checked. The prototype entry shell is now
     authored as engine-default splash → `WBP_Loading` →
     `WBP_MainMenu` → `L_TamerLab`. `GAME START` opens the combat map,
     `EXIT` quits, and Setting/Option are disabled `COMING SOON` placeholders.
     Entry-only `BP_EntryUIManager`, `BP_EntryPlayerController`, and
     `BP_EntryGameMode` compile with warnings treated as errors and are saved.
     After the owner saved `L_TamerLab`, Codex loaded and cleaned
     `L_TamerEntry`, assigned the entry GameMode, placed exactly one UI
     manager, and set `L_TamerEntry` as the editor/game startup map. The owner
     later verified Loading → Main Menu → `GAME START` → `L_TamerLab` without
     runtime errors.
  5. `docs/orders/order-M5-ui.md`의 🟢 주문을 기준으로 기존
     `WBP_TamerHUD`를 확장했다. `WBP_PartySlot`, `WBP_BossBar`,
     `WBP_Result`를 새로 만들고 HUD에 전환 단계의 파티 슬롯 7개, Skill 1/2 버튼과
     쿨다운 바, 보스 패널, 결과 패널을 배치했다. 기존 `SetBossHUD`와
     `ShowMatchResult` 호출은 새 패널로 라우팅했고
     `SetSkillCooldownHUD`를 추가했다. 당시 `BPC_Party.MaxPartySize`는 7로
     변경했지만, D-0021이 목표 계약을 기본 해금 코스트 3 → 최대 9로
     갱신했으므로 이 값과 7개 슬롯은 전환 구현이다. 다섯 Blueprint의 warnings-as-errors 컴파일과
     targeted save가 성공했다. 이 전환 상태는 아래의 실제 파티 데이터,
     D-0022 선택, 쿨다운, 보스 Phase, 결과 UI 작업으로 대체됐다.
  6. 🟢 파티 UI 작업 중 실제 로스터 회귀를 확인했다. 원인은
     `L_TamerLab`에 Allied `BP_LearningAI`가 한 개만 남아 있던 것이었다.
     `BP_LearningAI.ReceiveBeginPlay`의 Allied 전용
     `BP_Trainer.BPC_Party.RegisterMember(self)` 경로는 유지하고,
     레벨에 Allied 인스턴스 두 개를 추가해 실제 파티를 세 마리로
     복구했다. Hostile/Neutral은 등록하지 않는다. 저장 후 표준 PIE의
     최신 로그는 `[BPC_Party] 3`이며 `Blueprint Runtime Error`,
     `Accessed None`, `Compiler Error` 패턴은 없다. 다음은 owner PIE에서
     세 마리의 실물과 E 명령 반응을 화면으로 확인했다. 이어서
     `WBP_TamerHUD.RefreshPartyHUD`를 구현해 `PartyMembers`의 실제 Actor명,
     `BPC_Health` HP 비율, `IsDown` 상태를 7개 고정 슬롯에 매 Tick
     반영하도록 연결했다. 미사용 슬롯은 `Collapsed` 처리하며 현재
     데이터 ID 연결 전 속성 표시는 `Neutral` 임시값이다. HUD는
     warnings-as-errors 컴파일 및 저장을 통과했다. Owner PIE에서 세 슬롯의
     이름/HP와 ACTIVE↔DOWN, 부활 후 밝기 복귀가 확인됐다. 이어서
     `BP_Trainer.SelectedPartyIndex`, HUD 미러 변수와
     `SetSelectedPartyIndexFromTrainer`, 선택 슬롯 1.08 배율 표시를
     작성·컴파일·저장했다. `BP_Trainer`의 숫자키 1/2/3 체인에서 HUD
     setter를 각각 0/1/2로 호출했고 owner PIE에서 선택 강조 작동을
     확인했다. 이어 `WBP_TamerHUD.SetSkillCooldownHUD`의 누락된 실행선을
     두 `Set Percent` 노드에 연결하고, `BP_Trainer`에 Skill 1/2의
     Duration/Remaining Float 변수와 5초/8초 기본값을 추가했다. Skill 1은
     입력 소비, Tick 감소, 정규화 HUD 전달까지 owner PIE로 확인됐다.
     2026-08-01 자동 패스에서 Skill 2의 RMB 소비/감소/HUD 경로, 실제
     BossPhase 텍스트 공급, 숫자키 4/5/6/7의 인덱스 3/4/5/6 선택 경로를
     추가했다. 숫자키 1–7 전체는 `PartyMembers IsValidIndex`를 먼저
     통과한 슬롯만 선택하도록 보강했고, 관련 Blueprint의
     warnings-as-errors 컴파일과 저장을 통과했다. `Tab`도
     SelectedPartyIndex 증가 후
     `Max(PartyMembers.Length, 1)`로 보호한 modulo 결과를 저장하고 HUD에
     전달하도록 작성했으며, 정적 연결 검사·컴파일·저장을 통과했다.
     Owner completed the 2026-08-02 QA sheet: boss HUD items 3/4 and the
     dependent final regression item 14 failed. Inspection found
     `WBP_BossBar.SetBossData` had data pins but no execution chain. The chain
     is now restored, positive health shows/updates the panel, and zero health
     collapses it; compile and targeted save pass. Owner PIE subsequently
     confirmed BossPhase, boss HP, VICTORY, DEFEAT, and Enter restart. D-0022
     also supersedes the old Tab selection cycle. `WBP_TamerHUD` now provides
     slots 1–9 and `Tab` pages rows 1–5/6–9 without changing selection; keys
     1–9 are guarded by occupied array indices; `0` selects all using index
     `-1`. Middle Mouse refreshes the hostile lock-on target and reports
     success/failure. `BPC_Command.IssueCommand` now writes command Blackboard
     values only for the selected array index, or every member when the HUD
     index is `-1`. The three affected Blueprints passed warnings-as-errors
     compile and targeted save. On 2026-08-06 owner PIE verified selected-only
     member 1 `E`, member 2 lock-on `Q`, member 3 `R`, `0` all-party `Q`/`E`,
     safe no-target feedback, and member-2 selection preservation across
     `Tab`. Exact next action: create and save C05's four canonical command
     Enums, then author `S_TamerCommandEvent` before Blueprint wiring begins.
- Non-blocking: add/size the `L_TamerLab` NavMeshBoundsVolume and confirm green
  coverage (`P`).

## Away Handoff — 2026-08-02

- TD-001 is active: owner-only PIE checks are queued while independent
  automatic work continues.
- The consolidated return QA is
  `docs/qa/away-qa-2026-08-02.md`.
- `L_TamerLab` now has both `NavMeshBoundsVolume_1` and
  `RecastNavMesh-Default`; automatic bounds inspection reports X/Y
  `-1000..1000`, Z `-100..300`. Only the visual `P` green-coverage check is
  pending.
- Latest implementation-order preflight found the live Unreal data layer is
  still v1 (`DT_Monster` 21, `DT_Synergy` 8), while CSV is v2 (30/14 plus new
  Evolution/Relic/Weapon tables). Do not force re-import until `E_Tier`,
  `E_Origin`, `E_Function`, and revised/new row Structs exist and are saved.
- D-0023 defines `Start` as the first combat node of every run. The canonical
  enum list and validator now include it, and `scripts/validate-data-layer.ps1`
  passes. Live Unreal `E_NodeType` still needs the `Start` enumerator added and
  saved before the v2 DataTable import.
- `docs/data/import-plan-v2.md` now records the safe v2 dependency/import
  sequence. While the owner is away, Enum/Struct editor authoring and PIE are
  the only hard boundaries; static/spec work continues.
- Direct Notion verification is unavailable because this session has no
  Notion search/fetch tool connection. Claude-authored repository orders were
  reconciled instead. Reconnect the Notion app before the next source-level
  Notion audit.
- D-0024 resolves the balance-data hold: Dagger is now the sole cost-0 demo
  starting weapon, Slingshot is a provisional 150-cost unlock, and Relic
  magnitudes live in `DT_Relic.Value` with units documented in
  `docs/data/BALANCE_TEMP.md`. These remain explicitly provisional until the
  formal balance pass.
- A fresh MCP inventory confirms the editor still has only the old seven
  enums, four row structs, and four DataTables. No safe enum-member or
  user-struct-field authoring tool is exposed, so v2 import remains correctly
  blocked at the human schema-save boundary rather than risking field loss.

## Verification Snapshot

- 2026-08-07 A02 visible-pose repair regenerated/audited all eight Trainer
  clips after correcting source Retarget Root `None` → `pelvis` and collapsing
  25 duplicated retarget ops to one five-op stack. Each clip has 41
  target-skeleton tracks, zero unresolved tracks, and a reference-different
  pose; cache-disabled `TamerAnimationAudit` exited `0`
  (`Audited=8 Failed=0`). `BP_Trainer` has exactly one SCS animation driver
  with the exact profile assignment.
- Jump is now a real runtime path: Falling plays the Jump sequence once,
  airborne locomotion is suppressed, and Landed resumes Idle/Move. Death is
  terminal. Independent cold UBT succeeded and whole-project Blueprint compile
  finished with zero errors/warnings/failed loads. The remaining gate is the
  deferred human visual preview/PIE confirmation after reopening the Editor.

- Read-only check: `Unreal/Unreal.uproject` exists.
- Read-only check: `Unreal/Source` does not exist; this is acceptable under
  D-0009.
- `Get-ChildItem Unreal -Recurse -Filter L_TamerLab.umap -File` exited 0 and
  found `Unreal/Content/Tamer/maps/L_TamerLab.umap` (46,799 bytes,
  2026-07-23 00:24:19 KST).
- `Unreal/Saved/Logs/Unreal.log` records three `MapCheck` results with zero
  errors and zero warnings, and three matched PIE start/stop pairs at
  00:21-00:23 KST.
- The same log records `Unable to find RecastNavMesh instance`; M0 is
  functionally done but carries this NavMesh hardening item as residual.
- The authoritative asset/log inventory and archive evidence for this work
  session is recorded in the M0-M3 milestone evidence sections.
- `BTS_FindPlayer` saved at 16:19:09 and `BT_LearningAI` at 17:00:53 KST.
  Binary strings confirm the command keys, enum branches, Blackboard
  read/write operations, and all three Behavior Tree command conditions.
- 2026-07-24 owner PIE/debugger evidence supersedes binary-only inference:
  FreeHunt, party-wide E Follow, automatic Follow completion, party-wide Q
  AttackTarget, and dead-target cleanup all pass.
- 2026-07-25 latest PIE starts with `No blueprints needed recompiling`; the
  inspected log tail contains no Blueprint runtime/Accessed None error and the
  owner confirms Allied revival works. However, the same run logs only
  `[BPC_Party] 1`, so party-size/non-duplication remains explicitly open.
- 2026-07-28 reconciliation confirmed that the Unreal assets have no later
  timestamps than `L_TamerLab` at 2026-07-25 01:41:07 KST and the latest
  Unreal log is still the 2026-07-25 session. The merge-created older
  M3-4D-1 cursor was therefore stale and has been corrected from asset/log and
  owner-PIE evidence.
- 2026-07-28 owner visual PIE confirmation: three members exist at start; one
  ally downs and revives; three remain afterward with no fourth duplicate.
  Direct inspection of that session's log nevertheless finds only
  `[BPC_Party] 1` and `2`. This remains an evidence conflict, not a completed
  count gate.
- The same current PIE records `No blueprints needed recompiling`, emits
  `BTT_AttackTarget` health values, and contains no matched Blueprint runtime
  or Accessed None error in the inspected session evidence.
- 2026-07-28 18:22 KST final PIE records `No blueprints needed recompiling`,
  then `[BPC_Party] 1`, `2`, `3`, and final length `3`. The owner previously
  confirmed one ally downs/revives while the party remains three with no
  duplicate. This closes the final M3 gate.
- 2026-07-29/30 owner PIE verifies mixed melee/ranged waves, one-time boss
  PhaseTwo/Ranged transition, automatic Wave1→Wave2→Wave3 progression,
  `Victory`, and Trainer-death `Defeat` with no subsequent wave advancement.
  The latest inspected PIE segment contains no `Blueprint Runtime Error`,
  `Accessed None`, or `Compiler Error`.
