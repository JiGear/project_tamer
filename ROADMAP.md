# Roadmap

Goal: Build a small third-person Tamer arena prototype while learning Unreal
Blueprints and Behavior Trees: one trainer directs allied creatures against
hostile AI, progressing from a visible chase loop to commands, combat, waves,
and a presentable playable slice. Blueprint is the primary learning surface;
C++ is introduced only after a Blueprint implementation proves the need.

## Cursor

- **Next action:** M4 is **DONE**. M5 HUD/feedback calls are compiled, saved,
  and owner-PIE-visible through the Wave3 Victory state: health, command, wave,
  boss, `VICTORY`, and `ALLY REVIVED` render together. The first Defeat PIE
  exposed a latent revive race: `ALLY REVIVED` appeared and attacks resumed
  after `DEFEAT`. The correction now stops every `BP_LearningAI` rather than
  only `SpawnedEnemies`, and `ReviveFromDown` aborts when the Wave Manager has
  ended the match. Trainer movement/collision disable, `TRAINER DOWN`, and the
  1.5-second hide remain in place. Owner PIE re-verification passed: no
  post-Defeat revive appears and AI remain stopped. The observed startup
  `LoadCurrentWave -> TamerHUD None` path is now guarded by executable
  `Is Valid(TamerHUD)` before the terminal `SetWaveHUD` call; compile and
  targeted-save gates pass. Owner PIE confirmed that the warning is gone and
  Wave1 still begins. Restart/replay is now authored: Victory/Defeat directs
  the player to press Enter, and `BP_Trainer` only reopens `L_TamerLab` when
  `BP_WaveManager.bMatchEnded` is true. Compile and targeted-save gates pass;
  clean-session replay PIE verification is next, followed by tuning.
  M4-1A through M4-3 are owner-PIE-verified: shared-parent melee/ranged enemies
  run the existing BT contract, the ranged branch attacks successfully, and
  the boss changes once from `PhaseOne`/Melee to `PhaseTwo`/Ranged at 50%
  health. M4-4 wave data, four spawn points, the wave manager, mixed enemy
  spawning, alive-enemy counting, wave-clear polling, and automatic
  Wave1→Wave2→Wave3 progression are authored. On 2026-07-29 the owner verified
  the full sequence reaches `Victory`. On 2026-07-30 the match-end guard was
  graph-inspected in `SpawnNextEnemy`, `CheckWaveClear`, `Victory`, and
  `EndDefeat`. The Trainer damage path now calls `EndDefeat`; owner PIE
  confirms `Defeat` and no subsequent Wave progression. The latest PIE segment
  contains no Blueprint runtime, Accessed None, or compiler error.
  The owner then expanded the M5 shell from the Notion flow specification:
  engine-default splash → loading/press-any-key → main menu → combat.
  `WBP_Loading`, `WBP_MainMenu`, `BP_EntryUIManager`,
  `BP_EntryPlayerController`, and `BP_EntryGameMode` are authored, compiled,
  and saved. `L_TamerEntry` has been duplicated as the isolated entry map.
  After the owner saved `L_TamerLab`, the duplicated entry map was cleaned of
  combat-only actors, assigned `BP_EntryGameMode`, given one
  `BP_EntryUIManager`, and configured as both editor and packaged-game startup
  map. The next gate is the start-to-combat PIE path:
  `L_TamerEntry` → Loading → Main Menu → `GAME START` → `L_TamerLab`.
  The subsequent 🟢 UI order is now structurally authored: the existing
  `WBP_TamerHUD` currently contains seven transitional party slots, two skill/cooldown controls, a
  dedicated boss widget, and a dedicated Victory/Defeat widget.
  `BPC_Party.MaxPartySize` is currently 7. D-0021 supersedes this as the target
  contract: unlocked summed-cost capacity starts at 3 and grows through future
  meta-currency upgrades to a hard cap of 9. All affected widgets and the party component
  compile with warnings treated as errors and are saved. A real-roster
  regression was then confirmed from recent PIE logs (`[BPC_Party] 1 → 1`).
  `BP_LearningAI.ReceiveBeginPlay` now registers only Allied runtime instances
  through `BP_Trainer.BPC_Party.RegisterMember(self)`; Hostile/Neutral are
  excluded. Scene inspection found only one level-placed Allied instance, so
  two Allied `BP_LearningAI` actors were restored and `L_TamerLab` was saved.
  The latest standard PIE logs `[BPC_Party] 3` with no runtime-error pattern;
  owner PIE confirmed all three Actors and their command response. Runtime
  roster-to-widget binding and ACTIVE/DOWN/Revive opacity were then
  owner-PIE-verified. Selection ownership and HUD highlight are now authored,
  compiled, and saved; only the three `BP_Trainer` key-chain calls into the
  HUD selection setter and their PIE gate remain before cooldown consumption
  and boss-phase source wiring. M5 is therefore not marked done.
- **Post-prototype experiment (D-0015):** after M5/playable-slice completion,
  build a minimal optional enemy-Trainer king-capture mode and playtest whether
  it is fun enough to replace, coexist with, or be removed from the main loop.
  Do not expand the current M3–M5 scope for it.
- **Non-blocking residual:** the older log reported no persistent
  `RecastNavMesh` instance. M3 movement PIE passed, but still confirm green
  `NavMeshBoundsVolume` coverage (`P`) as M0 hardening.
- **Daily cursor:** Day 10 (`2026-08-01`). M5 remains in progress under
  `TD-005`: owner-only PIE/game-feel checks are collected in
  `docs/qa/M5-deferred-qa-2026-08-01.md`, while supported MCP authoring
  continues. Skill 1 was owner-PIE-verified before the QA pause. Skill 2 now
  has the same guarded RMB consume, Tick countdown, and normalized HUD feed;
  `WBP_TamerHUD` receives the real boss `BossPhase` instead of hard-coded
  `ACTIVE`. Direct party selection now covers keys 1–7 (indices 0–6), with
  every key guarded by live-roster `IsValidIndex`, and `BP_Trainer` passes
  warnings-as-errors compile and targeted save. Runtime
  verification of those new paths is deferred. `Tab` now increments the
  selected index and wraps it with `Max(PartyMembers.Length, 1)` protection;
  its static graph, compile, and save gates pass. D-0021 resolves the previous
  8/9 ambiguity; nine-slot HUD/input support is now pending, while actual
  capacity growth remains an R2 economy feature and the default stays 3.
- Open decisions at start target: 0 (pre-answer everything in
  `DECISIONS.md` during PLANNING).

## Milestones

| ID | Title | Depends on | Complexity | Status |
|---|---|---|---|---|
| M0 | Blueprint lab baseline | — | simple | DONE (NavMesh hardening residual) |
| M1 | First Behavior Tree: detect, chase, idle | M0 | simple | DONE (PIE-verified) |
| M2 | Allied/hostile teams and attack loop | M1 | complex | DONE (attack loop PIE-verified) |
| M3 | Trainer commands and three-creature party | M2 | complex | DONE (compile-clean and owner PIE-verified) |
| M4 | Enemy variants, boss, and waves | M3 | complex | DONE (Victory/Defeat owner-PIE-verified) |
| M5 | UI, feedback, tuning, and playable slice | M4 | complex | IN PROGRESS (Skill2, live boss phase, keys 1–7 + Tab authored; slots/keys 8–9 and deferred PIE/tuning remain) |
| R1 | Roguelike Phase 1 — run loop, branching map, capture, data layer | M5 | complex | PLANNED |
| R2 | Roguelike Phase 2 — evolution, elements, synergy, trainer/base meta | R1 | complex | PLANNED |
| R3 | Roguelike Phase 3 — desire augments, synergy, boss purify | R2 | complex | PLANNED |

## Roguelike Demo Track (post-M5, portfolio target)

Design source: Notion **"스토리 × 로그라이크 통합 설계 (P.A.T.I 기반)"** + system
sub-docs; data in `docs/data/*.csv` (see `docs/orders/order-data-layer.md`).
World/tone adopts the owner's P.A.T.I boss doc (욕망→변이 마물, 연민 톤, Class
등급). **Locked (2026-07-31):** 비비 protagonist · 후퇴(retreat) frame · boss
처치/정화 choice · Blueprint data layer (D-0018). **Reuse-first:**
party/team-enum/waves/boss-phase/capture are re-skinned narratively; nothing
rebuilt.

- **R1 — Phase 1 뼈대:** run loop (거점→원정→구역 노드→결과), StS-style branching
  map (Battle/Rest/Augment/Boss), 확률+선택+진정 capture, and the Blueprint data
  layer (enums/structs/DataTables per `order-data-layer.md`). Reuse WaveManager, the
  team-enum Hostile→Allied flip, and `BPC_Party`.
- **R2 — Phase 2 성장/조합:** XP→form-swap 진화 (reuse `BossPhase` pattern), 속성
  상성 (`DT_TypeChart`), **조합 시너지** (`DT_Synergy` — 속성/역할 트레잇, demo 2종),
  골드/정수 economy, 거점 meta unlock (코스트 예산 / 로스터 / 조련 도구).
- **R3 — Phase 3 깊이:** 욕망 증강 (분노/탐식 demo), boss 처치/정화 (Episode 1 =
  토토/Grass, reuse `BP_EnemyBoss`). Story beats (오프닝 + 에피소드 진입 분위기).

Demo (2주) scope anchor: 1 원정 · 3 구역 + 토토 boss · 마물 4~5 (C-tier + 토토) ·
욕망 2종 · 증강 1시점 · 처치/정화 최소 분기 · 거점 = 시작 마물 선택 + 코스트 해금 1.
Non-goals: full 20-roster / 5-desire set, multi-expedition, full lore. C++
adoption stays post-prototype (D-0009/D-0018); the CSVs are migration-ready.

## Post-Prototype Experiments

- **EX-1 — Enemy Trainer king-capture mode (D-0015):** give the Hostile side
  a Trainer/king objective and end the match when either Trainer dies. Start
  without a fully mirrored enemy command system, then evaluate the mode through
  playtesting before promoting it into the main roadmap.

## M5 Polish Notes

- On Defeat, the Behavior Tree/AI logic of already spawned units is now
  stopped rather than only blocking new spawns and wave polling. The lookup
  covers all `BP_LearningAI` Actors so level-placed units are included.
- Latent allied revive callbacks check `bMatchEnded` before restoring health or
  restarting AI, preventing post-Defeat revival.
- The placeholder Trainer death state now disables movement/collision, shows
  `TRAINER DOWN`, waits 1.5 seconds, and hides the Actor. Insert a real death
  animation before that delay after an animation asset is selected.
- Preserve the current one-shot match-end guard so Victory and Defeat cannot
  both complete.

## Dependency DAG

`M0 → M1 → M2 → M3 → M4 → M5`. This is intentionally linear because
each stage is a learning exercise built on assets authored in the prior stage.
Documentation and repository preparation may run independently when a human
editor gate blocks the dependent product path (TD-001).
