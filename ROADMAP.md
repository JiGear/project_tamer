# Roadmap

Goal: Build a small third-person Tamer arena prototype while learning Unreal
Blueprints and Behavior Trees: one trainer directs allied creatures against
hostile AI, progressing from a visible chase loop to commands, combat, waves,
and a presentable playable slice. Blueprint is the primary learning surface;
C++ is introduced only after a Blueprint implementation proves the need.

## Cursor

- **2026-08-13 T01 Tripo Bridge:** a local Art tooling side slice now collects
  Tripo Studio/API GLBs through a versioned provenance/license/budget manifest,
  validates GLB v2 structure and technical limits, and promotes eligible files
  as byte-identical quarantine → intermediate → Unreal import staging copies.
  The handoff contract permits only `/Game/Tamer/**`, never writes `.uasset`,
  and keeps actual visual import/PIE adoption human-gated. The existing v3 API
  adapter now has an explicit paid-call guard and a localhost-overridable base;
  syntax, six offline/mock tests, dry-run, hash identity, and the legacy asset
  pipeline QA pass. No paid task or remote change was made. Product cursor
  remains the pre-existing M5/C05/R1/Q01 residual queue.

- **2026-08-13 SlimeGreen provenance remediation:** exact base `81a0674` contained seven SlimeGreen product packages and one input PNG, despite the T01 continuity text above. No candidate-specific task/download reference, prompt, timestamp/model, cost/credit, license/plan review, source GLB, source SHA-256, or handoff existed. The successor candidate therefore removes all eight files from product adoption and records their rejected hashes in `docs/assets/slimegreen-tripo-quarantine-81a0674.md`. A newly manifested, source-hashed candidate plus human Editor load/cook and visual review is required before any SlimeGreen product adoption.

- **2026-08-08 R1 route/visibility correction:** `BP_Trainer` now has an
  idempotently bootstrapped third-person `TamerCameraBoom` +
  `TamerFollowCamera`; cold audits see one of each while the mesh remains
  visible and all eight animation sequences remain playable. The native route
  layout orders each depth from predecessor topology instead of lexical IDs,
  keeps the 1280x720 canvas readable, proves zero non-adjacent edge crossings,
  owns `GameAndUI` input while open, and preserves the selected Rest/action
  summary after the synchronous state refresh. Episode 1 keeps `L_TamerLab`
  as the persistent gameplay shell so level-placed party/WaveManager state is
  not destroyed; each Start/Fire/Water/Shrine/Rest/Treasure/Augment/Lore/Boss
  node now rebuilds a distinct collision/nav/shadow-free arena dressing.
  UBT, presentation/animation/run/command audits, idempotent camera bootstrap,
  and the four affected Blueprint compiles pass. Separate streamed `.umap`
  arenas remain after native party snapshot/restore rather than using unsafe
  `OpenLevel` now. Human visible/input verification stays queued by D-0030.

- **Q01 production presentation automatic closure (`dcdee55`):** the current
  playable slice now has an idempotently assigned shared audio profile and
  no-Tick movement/action audio components on Trainer and LearningAI; a
  deterministic Grass/Fire/Water/Boss Episode 1 dressing subsystem with
  collision/nav-safe perimeter composition and cooked VRS/LUT dependencies;
  and a shared route presentation style with GC-safe Slate brushes, accepted
  route feedback, and procedural fallback. UBT, presentation/run/command
  audits, scoped whole-product Blueprint compilation, whitespace checks, and
  independent audio/environment/UI reviews pass. The downloaded pack contains
  no purpose-built surface footstep set, and the Claude share was inaccessible,
  so audio taste, visible composition, animation timing, and visual parity stay
  in the D-0030 consolidated PIE queue. The follow-up ambient layer owns one
  0.18-volume loop for each theme and one exterior Grass leaf Niagara. Four
  project-owned `SC_Q01_*Ambient` cues loop exact immutable vendor Waves; two
  bootstrap runs leave the five ambience assets byte-identical, and the
  FreeParticle-inclusive Blueprint gate is clean. Raw Glow/Star remain unbound
  because finite, pause-safe completion is unproven. Q01 remains `IN PROGRESS`
  for D-0030 PIE, Claude visual parity, and a later finite accepted-route
  sparkle.

- **A02 visible-animation recovery (`b2f5717`):** the prior assigned
  `ABP_Trainer160` was an empty prepared shell, not a locomotion graph. Because
  MCP AnimGraph nodes did not survive compile/save, D-0036 authorizes a
  functionality-first, event-driven SingleNode fallback. One data-driven
  profile and one Trainer driver now loop Idle/Move from Character movement
  updates and play Command, Skill1, Skill2, Hit, and terminal Death from the
  existing accepted gameplay branches. Blueprint warnings-as-errors compile,
  targeted save, exact pin inspection, whitespace check, and final review
  pass. Owner-triggered Live Coding then completed at 18:22 KST with one
  changed package/class re-instanced, 29 functions remapped, and `Live coding
  succeeded`, so the required Editor native compile gate is clean. A02 remains
  `IN PROGRESS` only because visible animation PIE is deferred under D-0030;
  the Live Coding data-type warning also keeps cold UBT/package validation in
  the later release-compatibility queue.

- **Directive boundary:** TD-007 expired at 18:00 KST after the above
  17:50-started in-flight unit. New work follows the recorded M5 → R1 order;
  TD-001/003/004/008 remain active.

- **R1-Q1 compatibility closure:** dynamic route layout, deterministic enabled
  focus, and conservative world/widget/pause/input lifecycle cleanup are
  implemented. Candidate `4f3cefe` passes UBT, synthetic new-ID/sparse-depth
  bounds and overlap checks, every existing route/event check, whole-project
  Blueprint compilation, and final review. Human 1280x720/1920x1080 input and
  travel observation remains deferred under D-0030.

- **D-0035 quality compatibility rule:** each quality slice now closes its
  relevant Blueprint/native API, input, layout, runtime-state, and data-growth
  compatibility in the same unit. The next bounded R1 quality slice is route
  presentation compatibility: deterministic non-overlapping layout for new
  IDs/depths, deterministic keyboard/controller-ready focus, and idempotent
  screen/travel cleanup without changing reflected run data or route meaning.

- **2026-08-07 route-map and animation repair:** R1 now presents its complete
  9-node/11-edge graph as a temporary vertical map instead of a reachable-only
  button list. `GetAllMapNodes()` is deterministic and the route audit reports
  `RouteMapShape=true` plus `Valid=true`. Animation sequences remained intact;
  the runtime failure was `BP_Trainer.CharacterMesh0.AnimClass=None`, now
  restored to `ABP_Trainer160_C`. UBT and whole-project Blueprint compilation
  are clean. D-0030 keeps visual/PIE confirmation open, so neither A02 nor R1
  is marked complete from automatic evidence alone.

- **Ten-minute arena prototype automatic baseline (D-0033):** the existing
  Entry → Main Menu → three-wave arena → result/restart path is the first
  8–12 minute target. C05 now reaches runtime callsites: party registration
  initializes deterministic command-art slots, and selected Attack dispatches
  the canonical event through a compact `DispatchAttackCommand` function.
  Provisional wave counts are 3/4/5 including the Wave 3 boss. UBT, schema
  smoke, and project-wide Blueprint compilation pass with zero Blueprint
  errors/warnings/load failures. Human duration/game-feel remains queued.

- **QA scheduling (D-0030):** human Editor-preview and PIE checks are now
  accumulated for one later consolidated owner pass. Automatic work continues
  on independent paths; deferred QA is never counted as passed. Required
  editor-authored schemas remain authoring dependencies rather than QA waivers.

- **C05 Step 1 native schema (D-0031):** the four canonical command enums and
  seven-field event are now reflected C++ types in `TamerRuntime`; Attack and
  Follow builders plus invariant validation are compiled. Hidden UBT and the
  reflection commandlet pass (`Valid=true`). The former manual Enum/Struct
  asset prerequisite is removed. Next C05 work is the WindRush ownership
  boundary and thin Blueprint integration; its Editor/PIE checks accumulate
  under D-0030.

- **C05 Step 2 native command-art core (D-0032):** deterministic Wolf A/B
  command-art ownership and WindRush eligibility/range/cooldown/payload logic
  now compile in `UTamerCommandArtComponent`. Headless smoke passes slot
  `0/1/other` initialization. `BP_LearningAI` now carries the native component
  and a compact `ReceiveCommandEvent` effect adapter: native success gates
  `LaunchCharacter` and one damage-interface message. `BPC_Party` initializes
  the successful registration slot, while `BPC_Command` dispatches canonical
  Attack events through a separate compact function. Scale/HUD presentation
  and PIE remain queued.

- **S01 systemization source pass (2026-08-07):** A02's temporary runtime
  world scan, raw input polling, reflected Blueprint-property reads, collision
  death inference, and Trainer-only animation paths are removed. A reusable
  animation `PrimaryDataAsset` contract and explicit event API now compile in
  `TamerRuntime`; root-based read-only multi-asset auditing lives in the new
  editor-only `TamerEditor` module. Hidden UnrealEditor UBT passed and the
  headless audit passed on eight assets. Stop at the owner boundary: create
  and assign one profile, compile the affected Blueprints, then preview/PIE.
  Party-key, skill-slot, HUD-roster, C05 event, and R1-stub cleanup remain the
  ordered systemization queue rather than being mixed into the same Blueprint.

- **A02 native-source reconciliation (2026-08-07):** `Unreal/Source/TamerRuntime`
  (`TamerAnimationDriverComponent`, `TamerAnimationBootstrapSubsystem`) was
  reconciled to explicit `BlueprintCallable` event-driven APIs — raw
  input/health/collision/reflection/world scans, `Tick`, `SetAnimationMode`, and
  `PlayAnimation` were removed in favor of a `DefaultSlot` dynamic-montage
  approach and a death terminal guard. A focused prohibited-pattern `rg` had
  zero hits, `git diff --check` exited `0`, and a GPT UE5.8 header read-only
  review had no findings, all against base/head `4a3d621` with an already-dirty
  working tree. The first UBT attempt (`Build.bat UnrealEditor Win64
  Development -Project=...\Unreal.uproject -WaitMutex`) exited `6` before
  product compilation because Windows SDK `10.0.19041.0` was not found; this
  failed attempt is kept on record, not erased. **A retried run of the same
  command exited `0`:** stdout
  `C:\Users\user\AppData\Local\Temp\tamer-a02-ubt-20260807.out.log`, empty
  stderr, MSVC `14.44.35228`/Windows SDK `10.0.26100.0`, compiling
  `TamerRuntime.cpp` and the other three sources and linking
  `UnrealEditor-TamerRuntime.lib`/`.dll` to `Result: Succeeded` in 81.05
  seconds. A GPT read-only review confirmed the built
  `UnrealEditor-TamerRuntime.dll` plus lib/PDB/module metadata with zero
  compile findings (the log's `[Upgrade]` message is `BuildSettingsVersion`
  compatibility guidance, not a compile error). **C++ compilation is now
  proven.** Module load, reflected Blueprint node exposure, ABP/BP wiring,
  Blueprint compile, preview, and PIE are still unproven, so A02 stays
  `IN PROGRESS` and no milestone completion is claimed. C05 runs after A02 and
  remains blocked on the missing human-authored canonical Enum/Struct schema
  assets, and R1 remains blocked on its own human schema gate. See
  `docs/milestones/A02-trainer-current-feature-animation.md` Progress Log and
  `docs/devlog/day-14-2026-08-07.md`.

- **Dispatch integration (2026-08-06):** R1 planning/design from local commit
  `922f414` is incorporated as `docs/design/R1.md` and
  `docs/milestones/R1-run-loop.md`. D-0026 records the run-loop/capture
  contract; TD-007/TD-008 record its temporary execution conditions. This
  planning import authored no Unreal product assets and does not displace the
  authoritative C05 Step 1 cursor. R1 remains `PLANNED` behind C05 and its
  dependent product work remains stopped at the human Enum/Struct schema gate.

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
  clean-session replay PIE verification passed for both terminal results;
  subsequent work continues with the D-0022 control slice and tuning.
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
  map. The start-to-combat PIE path passed:
  `L_TamerEntry` → Loading → Main Menu → `GAME START` → `L_TamerLab`.
  The subsequent 🟢 UI order is now structurally authored: the existing
  `WBP_TamerHUD` currently contains nine structural party slots, two skill/cooldown controls, a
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
  owner-PIE-verified. Selection ownership, HUD highlight, both cooldowns,
  live boss phase/HP, terminal result/restart, and D-0022 selected/all-party
  command wiring are authored and compile-clean. The owner passed the D-0022
  selected/all-party recipient baseline and proved that `Tab` preserves the
  effective selected member. Empty-page/empty-key presentation checks and final
  tuning remain, so M5 is not marked done.
- **Post-prototype experiment (D-0015):** after M5/playable-slice completion,
  build a minimal optional enemy-Trainer king-capture mode and playtest whether
  it is fun enough to replace, coexist with, or be removed from the main loop.
  Do not expand the current M3–M5 scope for it.
- **Non-blocking residual:** the older log reported no persistent
  `RecastNavMesh` instance. M3 movement PIE passed, but still confirm green
  `NavMeshBoundsVolume` coverage (`P`) as M0 hardening.
- **Daily cursor:** Day 14 (`2026-08-07`). A02's native `TamerRuntime` source
  was reconciled to event-driven `BlueprintCallable` APIs and passed a
  read-only rg/`git diff --check`/GPT header review. The first UBT attempt
  exited `6` (Windows SDK `10.0.19041.0` missing); a retry with SDK
  `10.0.26100.0` exited `0` with `Result: Succeeded`, so C++ compilation is
  now proven while module load, BP wiring, Blueprint compile, preview, and
  PIE remain open. The active dependent path is finishing A02 (open the
  Editor to confirm `TamerRuntime` module load/native node exposure → thin BP
  event-call wiring → Blueprint compile → owner preview/PIE) before C05 Step
  1's Enum/Struct schema creation resumes.
- **Day 13 (`2026-08-06`, superseded above):** The owner PIE-verified D-0022's
  selected-only and all-party Q/E/R recipient behavior, safe no-target lock-on,
  and selection preservation across `Tab` paging. C05 Step 1 is now the active
  dependent path: create and save the four canonical command Enums, then the
  seven-field `S_TamerCommandEvent`, before any Blueprint wiring references
  them. C05 still runs before the broad R1 data migration; capacity economy
  remains R2 work.
- **Immediate combat insertion (2026-08-05):** after the remaining M5/D-0022
  owner PIE gate, run `C05` before the broad R1 data migration. C05 is limited
  to the Notion-canonical common command event and one `WindRush` vertical
  slice using two fixed same-species test creatures. It must preserve the
  current Q/E/R and BT contracts; Link(F), tactics, capture, evolution, and
  full DataTable authoring remain outside this slice.
- **Parallel data preflight:** Claude's latest implementation kickoff was
  reconciled. D-0023 resolves `ZONE_01.NodeType=Start` as the first combat node
  of every run, and the CSV v2 validator now passes. Live Unreal remains on
  the v1 Monster/Synergy schemas, so destructive/field-losing re-import is
  intentionally blocked until the revised User Defined Enums/Structs are
  saved, including adding `Start` to `E_NodeType`. The migration reference surface is narrow (`S_MonsterRow` →
  `DT_Monster`, `BP_DataLayerSmokeTest`).
- **Away execution register:** safe automatic work, editor prerequisites, and
  remaining owner actions are consolidated in
  `docs/plan/away-execution-2026-08-02.md`. D-0024 resolves the former
  data/economy hold: Dagger is the cost-0 starting weapon and Relic magnitudes
  use explicit provisional data until the formal balance pass.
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
| M5 | UI, feedback, tuning, and playable slice | M4 | complex | IN PROGRESS (result/restart and D-0022 recipient/selection baseline owner-PIE passed; presentation/tuning residuals remain) |
| A01 | Trainer 160 cm rigged visual preview import | M1 | simple | DONE (owner PIE: corrected character visible, scale/ground placement acceptable, movement works; animation hookup deferred) |
| A02 | Trainer current-feature animation integration | A01/D-0025 | complex | IN PROGRESS (eight target-bone animation clips regenerated/audited; event-driven Idle/Move/Jump/Command/Skill/Hit/Death driver and BP calls authored; cold UBT, animation audit, and whole-project Blueprint compile clean; only deferred human preview/PIE visibility remains) |
| C05 | Combat v0.5 vertical slice — command event and WindRush | M5/D-0022 baseline | complex | IN PROGRESS (Step 1 native schema compile/reflection-clean; Step 2 ownership/integration next) |
| R1 | Roguelike Phase 1 — run loop, branching map, capture, data layer | C05 | complex | IN PROGRESS (native route/event run integrated with the three-wave arena; 30-monster/5-zone DataTables and deterministic smoke pass; capture and human PIE remain) |
| R2 | Roguelike Phase 2 — evolution, elements, synergy, trainer/base meta | R1 | complex | PLANNED |
| R3 | Roguelike Phase 3 — desire augments, synergy, boss purify | R2 | complex | PLANNED |
| T01 | Tripo collection, validation, and Unreal staging bridge | — (Art tooling side slice) | simple | DONE (offline/mock gates; real candidate Editor review remains per asset) |

## Roguelike Demo Track (post-M5, portfolio target)

Design source: Notion **"스토리 × 로그라이크 통합 설계 (P.A.T.I 기반)"** + system
sub-docs; data in `docs/data/*.csv` (see `docs/orders/order-data-layer.md`).
World/tone adopts the owner's P.A.T.I boss doc (욕망→변이 마물, 연민 톤, Class
등급). **Locked (2026-07-31):** 비비 protagonist · 후퇴(retreat) frame · boss
처치/정화 choice · Blueprint data layer (D-0018). **Reuse-first:**
party/team-enum/waves/boss-phase/capture are re-skinned narratively; nothing
rebuilt.

- **R1 — Phase 1 뼈대:** run loop (거점→원정→구역 노드→결과), StS-style branching
  map (Battle/Event/Rest/Augment/Boss), 확률+선택 capture, and the native reflected
  runtime DataTables generated from `docs/data/*.csv` per D-0034. Reuse WaveManager, the
  team-enum Hostile→Allied flip, and `BPC_Party`.
- **R2 — Phase 2 성장/조합:** XP→form-swap 진화 (reuse `BossPhase` pattern), 속성
  상성 (`DT_TypeChart`), **조합 시너지** (`DT_Synergy` — 속성/역할 트레잇, demo 2종),
  골드/정수 economy, 거점 meta unlock (코스트 예산 / 로스터 / 조련 도구).
- **R3 — Phase 3 깊이:** 욕망 증강 (분노/탐식 demo), boss 처치/정화 (Episode 1 =
  토토/Grass, reuse `BP_EnemyBoss`). Story beats (오프닝 + 에피소드 진입 분위기).

Demo (2주) scope anchor: 1 원정 · 3 구역 + 토토 boss · 마물 4~5 (C-tier + 토토) ·
욕망 2종 · 증강 1시점 · 처치/정화 최소 분기 · 거점 = 시작 마물 선택 + 코스트 해금 1.
Non-goals: full roster art / 5-desire set, multi-expedition, full lore. D-0034
authorizes the reusable native runtime/import layer; the CSVs remain canonical.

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
