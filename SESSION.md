# Session Handoff

## Current State

- Development started on 2026-07-22 for all planned milestones.
- UE 5.8 Blueprint project exists at `Unreal/Unreal.uproject`; it currently has
  no C++ `Source/` module, by design.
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
- Active directive TD-005 (this 2026-08-01 session): the owner cannot perform
  PIE/game-feel QA, so every human-only check is queued in
  `docs/qa/M5-deferred-qa-2026-08-01.md` while supported automatic authoring
  continues. Compile/save evidence is not runtime evidence.
- TD-002 expired when the owner returned from travel; Unreal work is no longer
  paused by that temporary directive.
- D-0015 defers the enemy-Trainer king-capture idea until after the M5
  playable prototype. It does not change the active M3 scope.

## Next Product Action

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
     PIE must verify a terminal result, Enter restart, clean Wave1/HUD reset,
     and no stale result/error, then tune the playable pass. A real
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
     manager, and set `L_TamerEntry` as the editor/game startup map. Exact
     next: run the start-to-combat PIE gate and verify Loading → Main Menu →
     `GAME START` → `L_TamerLab` without runtime errors.
  5. `docs/orders/order-M5-ui.md`의 🟢 주문을 기준으로 기존
     `WBP_TamerHUD`를 확장했다. `WBP_PartySlot`, `WBP_BossBar`,
     `WBP_Result`를 새로 만들고 HUD에 전환 단계의 파티 슬롯 7개, Skill 1/2 버튼과
     쿨다운 바, 보스 패널, 결과 패널을 배치했다. 기존 `SetBossHUD`와
     `ShowMatchResult` 호출은 새 패널로 라우팅했고
     `SetSkillCooldownHUD`를 추가했다. 당시 `BPC_Party.MaxPartySize`는 7로
     변경했지만, D-0021이 목표 계약을 기본 해금 코스트 3 → 최대 9로
     갱신했으므로 이 값과 7개 슬롯은 전환 구현이다. 다섯 Blueprint의 warnings-as-errors 컴파일과
     targeted save가 성공했다. 다음은 파티 실데이터/선택 상태/스킬
     쿨다운 소비/보스 Phase 소스를 연결한 뒤 🟢 PIE 체크리스트를
     수행하는 것이다.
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
     새 런타임 검증은 TD-005에 따라 유예돼 있다. D-0021에 따라 다음
     자동 구현은 HUD/입력 슬롯 8/9 확장이며, 실제 코스트 해금은 R2에서
     기본 3, 재화 업그레이드, 하드캡 9를 분리해 구현한다. 정확한 다음
     단계는 자동 확장 후 복귀 시 deferred QA 실행과 그 결과 기반 튜닝이다.
- Non-blocking: add/size the `L_TamerLab` NavMeshBoundsVolume and confirm green
  coverage (`P`).

## Verification Snapshot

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
