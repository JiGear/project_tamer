# R1 — Run Loop, Branching Map, Zone, and Capture

## 2026-08-07 route-map presentation evidence

Writer allowlist was rebound for this source-faithful presentation slice to:
`Unreal/Source/TamerRuntime/{Public,Private}/TamerRun{Screen,Subsystem}.*`,
`Unreal/Source/TamerEditor/Private/TamerRunPrototypeAuditCommandlet.cpp`, and
`docs/design/R1-route-map-ui.md`, plus this milestone/session/roadmap/devlog
evidence. This changes no route meaning, public data meaning, owner gate, or
remote/destructive authority.

- Replaced the native reachable-button list with a full 9-node, 11-edge
  vertical expedition map. Locked, reachable, and resolved nodes/edges have
  distinct presentation; connector paint is behind non-overlapping hit boxes.
- `GetAllMapNodes()` provides deterministic `Depth, NodeId` ordering. The
  route audit now asserts `RouteMapShape=true` before exercising every
  pre-existing Water/Treasure, Fire/Shrine, Rest, Augment, Lore, and Boss path.
- UBT: exit `0`, `Result: Succeeded`.
- `TamerRunPrototypeAudit`: exit `0`, `RouteMapShape=true`, final
  `TAMER_RUN_PROTOTYPE_SUMMARY Valid=true`.
- Whole-project `CompileAllBlueprints`: completed with `0 errors`, `0 warnings`,
  and `0 blueprints that failed to load`. Optional profiler DLL load messages
  are engine startup diagnostics, not Blueprint failures.
- Human map appearance/input verification remains deferred under D-0030.

Evidence candidate: `ccb23f1329166c924dadb82fc4782906a1e4f76b`.

| Command | Exit/result | Log |
|---|---|---|
| `Build.bat UnrealEditor Win64 Development -Project=C:\develop\project_tamer\Unreal\Unreal.uproject -WaitMutex -MaxParallelActions=2` | `0`, `Result: Succeeded` | `C:\Users\user\AppData\Local\Temp\tamer-evidence-ccb23f1\ubt.log` |
| `UnrealEditor-Cmd.exe ... -run=TamerRunPrototypeAudit -unattended -nullrhi -NoAssetRegistryCache` | `0`, `RouteMapShape=true`, `Valid=true` | `C:\Users\user\AppData\Local\Temp\tamer-evidence-ccb23f1\route.log` |
| `UnrealEditor-Cmd.exe ... -run=CompileAllBlueprints -ShowResultsOnly -unattended -nullrhi -nop4 -NoAssetRegistryCache` | `0 errors`, `0 warnings`, `0 failed loads` | `C:\Users\user\AppData\Local\Temp\tamer-evidence-ccb23f1\compile-all-blueprints.log` |

## Objective

Build the first deterministic R1 vertical slice: Base → Expedition → preselected
`Start` node (`ZONE_01`) → one data-driven encounter → one capture choice →
return to the reachable map. R1 is allowed to advance ahead of the remaining M5
owner PIE only while TD-007 is active. M5 remains independently in progress.

### 2026-08-07 route/event implementation delta

D-0034 authorizes a broader pre-capture playable slice while keeping capture
unfinished. The existing arena now supplies the three combat beats, and the
native run layer inserts Fire/Water route selection plus Shrine, Treasure,
Rest, Augment, and Toto lore nodes between them. CSV import produces native
DataTables with 30 monster rows and five zone rows; runtime enemy identity is
assigned without cloning enemy Blueprints.

Automatic evidence for implementation commit `c220ae3`:

- UBT `UnrealEditor Win64 Development` → exit `0`, `Result: Succeeded`.
- `TamerRunDataImport` → exit `0`, `Valid=true Monster=30 Zone=5`.
- `TamerRunPrototypeAudit` → exit `0`; Water/Treasure, Fire/Shrine,
  Rest, Augment, Toto lore, and boss checks are all `true`, catalog `30`.
- `BP_WaveManager` warnings-as-errors compile and targeted save passed through
  Unreal MCP. The new bridge node is between `Clear SpawnedEnemies` and
  `Set CurrentWaveIndex`; the surrounding nodes were spaced left-to-right.
- whole-project `CompileAllBlueprints` → result `0`, 0 errors, 0 warnings,
  0 failed loads.
- `[사람·PIE]` remains deferred under D-0030; capture remains unfinished.

## Complexity

`complex`

## Decisions and temporary bindings

- D-0018 through D-0024 remain binding.
- D-0026 defines the R1 map, node-stub, party-persistence, and final capture
  contracts.
- TD-001, TD-003, TD-004, TD-007, and TD-008 apply to every R1 dispatch.
- TD-008 limits this first cycle to one fixed defeated-monster candidate and a
  100% capture result; probability, mark, and capacity behavior remain next-cycle
  work rather than being deleted from the target contract.

## Dependency order

1. Owner saves the required Unreal Enum/Struct schema without field loss.
2. Import and verify the compatible v2 DataTables.
3. Author RunState and the explicit deterministic three-depth map graph.
4. Route `Start`/Battle to one data-driven zone encounter using existing wave
   and party behavior.
5. Record defeated Monster IDs and present the TD-008 capture stub.
6. Join the captured monster immediately, persist party state, and return to
   the reachable map.
7. Compile, run focused automation where available, review once, then stop at
   the owner PIE checklist.

## Owned paths

Design writer:

- `docs/design/R1.md`

Product writer after the schema gate:

- `Unreal/Content/Tamer/Data/Enums/E_NodeType.uasset`
- `Unreal/Content/Tamer/Data/Enums/E_Tier.uasset`
- `Unreal/Content/Tamer/Data/Enums/E_Origin.uasset`
- `Unreal/Content/Tamer/Data/Enums/E_Function.uasset`
- `Unreal/Content/Tamer/Data/Enums/E_RunPhase.uasset`
- `Unreal/Content/Tamer/Data/Structs/S_MonsterRow.uasset`
- `Unreal/Content/Tamer/Data/Structs/S_SynergyRow.uasset`
- `Unreal/Content/Tamer/Data/Structs/S_EvolutionRow.uasset`
- `Unreal/Content/Tamer/Data/Structs/S_RelicRow.uasset`
- `Unreal/Content/Tamer/Data/Structs/S_WeaponRow.uasset`
- `Unreal/Content/Tamer/Data/Structs/S_ZoneRow.uasset`
- `Unreal/Content/Tamer/Data/Structs/S_RunPartyMember.uasset`
- `Unreal/Content/Tamer/Data/Structs/S_RunMapNode.uasset`
- `Unreal/Content/Tamer/Data/Structs/S_RunState.uasset`
- `Unreal/Content/Tamer/Data/Tables/DT_Monster.uasset`
- `Unreal/Content/Tamer/Data/Tables/DT_Synergy.uasset`
- `Unreal/Content/Tamer/Data/Tables/DT_Evolution.uasset`
- `Unreal/Content/Tamer/Data/Tables/DT_Relic.uasset`
- `Unreal/Content/Tamer/Data/Tables/DT_Weapon.uasset`
- `Unreal/Content/Tamer/Data/Tables/DT_Zone.uasset`
- `Unreal/Content/Tamer/Run/**`
- `Unreal/Content/Tamer/Tests/R1/**`

Separate sole-writer bindings (each dispatched on its own, never concurrently
with the list above):

- `Unreal/Content/Tamer/Waves/BluePrints/BP_WaveManager.uasset` — minimum
  `bRunEncounterMode` extension so legacy wave progression is reused rather
  than duplicated; legacy control flow must stay unchanged when the flag is
  false.
- `Unreal/Config/DefaultEngine.ini` — the single
  `GameInstanceClass=/Game/Tamer/Run/Core/BP_TamerGameInstance.BP_TamerGameInstance_C`
  line under the existing `[/Script/EngineSettings.GameMapsSettings]` section.

Conditional rebind, allowed only on compile evidence of stale pins/errors:

- `Unreal/Content/Tamer/Data/Tests/BP_DataLayerSmokeTest.uasset`

Remaining shared Wave/Party/AI/map assets are not writable. Root-cause evidence
may cause the coordinator to rebind a smallest source-faithful path after the
single-writer check. M5 widgets, `BP_Trainer`, `L_TamerLab`, `BPC_Party`,
`BP_LearningAI`, CSV source data, and unrelated product assets remain excluded.

## Definition of Done

1. `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/validate-data-layer.ps1`
   → exit 0 and `DATA_LAYER_OK`, including Monster 30, Synergy 14, Evolution 20,
   Relic 19, Weapon 5, and Zone 5.
2. **Blueprint compile gate (literal, runs only after the owner schema-save
   gate).** Executed out-of-sandbox in PowerShell by the main session, hidden
   and silent per the non-intrusive rule. This project has no C++ module, so
   `Build.bat` is never substituted as compile evidence.

   ```powershell
   $ueCmd = 'C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
   $project = (Resolve-Path '.\Unreal\Unreal.uproject').Path
   $config = (Resolve-Path '.\Unreal\Config\DefaultEngine.ini').Path
   $expectedGameInstance = 'GameInstanceClass=/Game/Tamer/Run/Core/BP_TamerGameInstance.BP_TamerGameInstance_C'
   $configured = @(Select-String -LiteralPath $config -SimpleMatch $expectedGameInstance)
   if ($configured.Count -ne 1) { $configured; exit 1 }
   $logDir = New-Item -ItemType Directory -Force -Path '.\Unreal\Saved\Logs'
   $logPath = Join-Path $logDir.FullName ('R1-Compile-' + [guid]::NewGuid().ToString('N') + '.log')
   $ueArgs = @(
     ('"' + $project + '"'),
     '-run=CompileAllBlueprints',
     '-ShowResultsOnly',
     '-unattended', '-nullrhi', '-nosplash', '-nosound', '-nop4',
     ('-abslog="' + $logPath + '"')
   )
   $proc = Start-Process -FilePath $ueCmd -ArgumentList $ueArgs -WindowStyle Hidden -PassThru
   if (-not $proc.WaitForExit(600000)) { Stop-Process -Id $proc.Id -Force; exit 124 }
   if ($proc.ExitCode -ne 0) { exit $proc.ExitCode }
   $compileLog = Get-Content -Raw -LiteralPath $logPath
   $bad = '(?im)Compiler Error|LogBlueprint: Error:|LogK2Compiler: Error:|LogCompileAllBlueprintsCommandlet: Error:|Failed to Load|LogDataTable: (Warning|Error):.*(property|row|import|convert|enum)'
   if ($compileLog -match $bad) { Select-String -LiteralPath $logPath -Pattern $bad; exit 1 }
   exit 0
   ```

   Expected result: exit 0; `DefaultEngine.ini` contains the expected
   `GameInstanceClass` line exactly once; the fresh log and the import
   transcript contain no Blueprint compiler error, no failed load, and no
   missing/converted-field DataTable warning.

3. **Focused deterministic R1 smoke (literal).** Same out-of-sandbox,
   hidden, null-RHI, silent execution rule.

   ```powershell
   $ueCmd = 'C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
   $project = (Resolve-Path '.\Unreal\Unreal.uproject').Path
   $saved = New-Item -ItemType Directory -Force -Path '.\Unreal\Saved'
   $reportRoot = Join-Path $saved.FullName ('Automation\R1-' + [guid]::NewGuid().ToString('N'))
   $logRoot = New-Item -ItemType Directory -Force -Path (Join-Path $saved.FullName 'Logs')
   $logPath = Join-Path $logRoot.FullName ('R1-Smoke-' + [guid]::NewGuid().ToString('N') + '.log')
   $ueArgs = @(
     ('"' + $project + '"'),
     '-unattended', '-nullrhi', '-nosplash', '-nosound', '-nop4',
     '-ExecCmds="Automation RunTests StartsWith:Project.Functional Tests.Tamer.Tests.R1;Quit"',
     '-TestExit="Automation Test Queue Empty"',
     ('-ReportExportPath="' + $reportRoot + '"'),
     ('-abslog="' + $logPath + '"')
   )
   $proc = Start-Process -FilePath $ueCmd -ArgumentList $ueArgs -WindowStyle Hidden -PassThru
   if (-not $proc.WaitForExit(600000)) { Stop-Process -Id $proc.Id -Force; exit 124 }
   if ($proc.ExitCode -ne 0) { exit $proc.ExitCode }
   $report = Get-Content -Raw -LiteralPath (Join-Path $reportRoot 'index.json') | ConvertFrom-Json
   if ($report.Succeeded -ne 1 -or $report.SucceededWithWarnings -ne 0 -or
       $report.Failed -ne 0 -or $report.NotRun -ne 0 -or $report.InProcess -ne 0) {
     $report | Select-Object Succeeded,SucceededWithWarnings,Failed,NotRun,InProcess
     exit 1
   }
   if (-not (Select-String -LiteralPath $logPath -SimpleMatch '[R1_SMOKE_OK]' -Quiet)) { exit 1 }
   exit 0
   ```

   Expected result: exit 0; report `Succeeded=1` with
   `SucceededWithWarnings`/`Failed`/`NotRun`/`InProcess` all 0; the fresh log
   contains `[R1_SMOKE_OK] seed=1001 zone=ZONE_01 candidate=MON_01
   party=MON_05|MON_01`. The test must assert the persistent
   `BP_TamerGameInstance` cast and its `Phase=Base`/`bRunActive=false`/
   `RunSeed=0` initial state, the stored seed-1001 map with reachable
   `R1_D1_START`, `R1_D1_START -> ZONE_01` with `NodeType=Start`,
   `Element=Grass`, monster set `MON_01|MON_02|MON_04`, exactly one
   `OnRunZoneCleared`, a TD-008 candidate of only defeated `MON_01` at chance
   100, Allied re-team plus exactly one `BPC_Party.RegisterMember`, state party
   `MON_05|MON_01`, and map return reachable `R1_D2_FIRE|R1_D2_WATER`.
   If the Functional Test is not discovered in the asset registry or headless
   PIE cannot run safely, record the command, exit code, log, report, and the
   absence — never convert it into a product pass — and stop at the smallest
   owner PIE gate.

4. `git status --short -- Unreal/Content/Tamer` → only paths bound to the active
   sole writer are listed. Run the design's section-8 changed-path check for the
   full allowlist including `Unreal/Config/DefaultEngine.ini` and
   `BP_WaveManager.uasset`.
5. `[사람·PIE]` Start at Base, enter Expedition, see the preselected Start node,
   clear the correct Grass encounter, accept the single capture candidate, and
   return to the map with the carried party and no runtime errors.

## Planning-cycle evidence — Day 13 (2026-08-06)

This cycle was planning/design/documentation only. Head SHA at the time of
these checks: `1299f23`. Branch: `dispatch-agent-commands`.

### Agent roles and what each produced

| Label | Scope | Recorded result |
|---|---|---|
| `R1-plan [hermes, planning-only, read-only]` (`task_d9799df130db`) | produced the dependency, decision, writer-path, DoD, and risk dossier without editing files | task completed; files modified: none |
| `R1-design [openai:gpt-5.6-sol, xhigh]` (`task_640fe255bc25`) | authored `docs/design/R1.md`; the coordinator concretized this milestone plan from the approved decisions and dossier | both documents exist as new untracked files; no product path touched |
| `R1-review [openai:gpt-5.6-sol, high]` (`task_d97b9853f499`) | read-only review of the design, plan, recorded decisions, and live schema evidence | confirmed the human schema barrier and found the GameInstanceSubsystem, writer-path, literal-DoD, stale-path, and directive-cursor issues |
| R1 design correction (`task_53430aeb8f6f`) | corrected `docs/design/R1.md` onto a `BP_TamerGameInstance` run-state owner | `BP_RunSubsystem` occurrences 0 in that design file; `git diff --check` pass; 0 Unreal product changes |
| `R1-docs [anthropic:claude-opus-4.8, planning/docs only]` | sole writer for the dispatch documentation set later reconciled into main's `SESSION.md`, `ROADMAP.md`, and `docs/devlog/day-13-2026-08-06.md` | this evidence section, the writer-path additions, and the literal DoD 2/3 commands |

Only evidence actually reported or independently re-run is recorded here. No
worker result is inferred.

### Re-run gate evidence (DoD 1)

Command:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/validate-data-layer.ps1
```

Output:

```text
DATA_LAYER_OK
Monster=30 Synergy=14 Evolution=20 Relic=19 Weapon=5
Augment=15 Skill=12 Zone=5 TypeChart=6 TrainerUpgrade=11
```

Exit code: `0`. DoD 1 is satisfied for the CSV source layer only. It says
nothing about the live Unreal DataTables, which remain v1.

### Independently verified negatives

- `git status --porcelain=v1 --untracked-files=all -- Unreal` → empty output,
  exit 0. **No Unreal product change was made in this cycle.**
- `git diff --check` → exit 0.
- Search within `docs/design/R1.md` for `BP_RunSubsystem` → 0 occurrences,
  confirming the implementation design now uses `BP_TamerGameInstance`.
  Evidence documents retain the old identifier when describing this check, so
  repository-wide zero is not claimed.
- **No Blueprint compile was run and none is claimed.** DoD 2 and DoD 3 are
  unexecuted; the editor was never launched in this cycle.
- Neither R1 nor M5 is complete. M5 stays `IN PROGRESS` at the D-0022 B-4 owner
  PIE gate; R1 stays `PLANNED` with design and plan authored.

### Directives applied

- **TD-007** (issued 2026-08-06, expires 2026-08-07 18:00 KST): R1 planning and
  local implementation may proceed before M5 B-4/B-5/C owner PIE. M5 stays
  `IN PROGRESS` and its owner gates are not waived. If TD-007 expires before the
  schema gate opens, R1 reverts behind M5 in the recorded dependency order and
  any in-flight unit finishes under TD-007.
- **TD-008** (issued 2026-08-06, expires at the end of this initial R1
  implementation cycle): one fixed defeated-monster candidate at 100% capture;
  capture probability, marks, and cost-budget handling are deferred, not
  deleted, from the D-0026 target contract.

### D-0026 clauses 5 and 6 as bound here

- **Clause 5 — party persistence.** Across zone transitions `MonsterId`,
  `Level`, `XP`, roster order, `CurrentHP`, and Down state persist. A captured
  monster joins the party immediately in the cleared zone and carries forward.
  This is what `SnapshotParty`/`RestoreParty` and `S_RunPartyMember` exist to
  guarantee, and the smoke asserts it as `party=MON_05|MON_01`.
- **Clause 6 — final capture target.** Up to three unique defeated-row
  candidates; provisional tier chances C/B/A/S/SS = 60/45/30/15/5 percent; a
  matching mark adds 40 percentage points capped at 95; Master is 100; an empty
  roll converts to Essence; over-capacity capture blocks pending an explicit
  swap; Toto requires a high/master mark. TD-008 replaces this **only** for the
  first cycle with the single fixed `MON_01` candidate at 100 percent. The stub
  and the full roll are never executed at the same time, and the stub never
  applies to Toto.

## Current human boundary

**Hard boundary: no R1 product development starts before the owner saves the
Unreal schema.** The live editor still has the v1 schema — the 2026-08-02 MCP
inventory found the old seven enums, four row structs, and four DataTables, and
the current read-only preflight still finds `E_NodeType` without `Start` and
`S_MonsterRow` with v1 fields only. No safe automatic operation can add members
to Blueprint User Defined Enums or fields to User Defined Structs, so importing
v2 now would silently drop or default fields.

Therefore the product path cannot import v2 or author the dependent run assets
until the owner saves the schema. The current single owner handoff document is
`docs/qa/data-layer-schema-handoff-2026-08-02.md`, whose repository path the
coordinator has already corrected to this workspace; the next verification-sized
chunk is adding `Start` to `/Game/Tamer/Data/Enums/E_NodeType` and submitting
the completion screenshot. Under D-0012 the remaining Enum/Struct saves follow
one chunk at a time.

Design, CSV validation, and non-destructive read-only preflight may proceed
independently under TD-001. No milestone completion is claimed at this boundary,
and no compile or PIE result is implied by it.

## Day 15 correction evidence — 2026-08-08

This correction keeps R1 `IN PROGRESS`; D-0030 human PIE is still open.

- UBT: `Build.bat UnrealEditor Win64 Development
  -Project=C:\develop\project_tamer\Unreal\Unreal.uproject -WaitMutex
  -MaxParallelActions=2` → exit `0`, `Result: Succeeded`.
- `TamerPresentationBootstrap`: final repeat → exit `0`,
  `TrainerChanged=false`, `Valid=true`.
- `TamerPresentationAudit`: exit `0`, `TrainerCamera=true`,
  `TrainerPawnAndMesh=true`, `EnvironmentSubsystem=true`, `Valid=true`.
- `TamerAnimationAudit -Root=/Game/Tamer/Characters/Trainer/Animations
  -CharacterClass=/Game/Tamer/AI/Characters/BP_Trainer.BP_Trainer_C` → exit
  `0`, eight animations, camera/spring arm `1/1`, `Failed=0`.
- `TamerRunPrototypeAudit`: exit `0`; `DynamicLayout=true`,
  `NewIdsAndSparseDepths=true`, `RouteEdgesDoNotCross=true`,
  `RestRoute=true`, final `Valid=true`.
- `TamerCommandSchemaAudit`: exit `0`, `Valid=true`.
- Scoped `CompileAllBlueprints` allowlist for Trainer, LearningAI, TamerGameMode,
  and WaveManager: exit `0`, 0 errors, 0 warnings, 0 failed loads.
- `git diff --check`: exit `0`.
- Independent read-only camera/bootstrap review: `APPROVE - no findings`.
- Independent flow review found two issues on its first pass: unconditional
  input-mode normalization and Event-body replacement. Both were corrected;
  focused UBT/run audit passed and re-review returned `APPROVE - no findings`.

The chosen transition is node-keyed arena reconstruction inside persistent
`L_TamerLab`, not `OpenLevel`. Actual top-level travel would currently destroy
the level-placed party, HP/Down/order, WaveManager ordinal/timers, and HUD.
Separate streamed zone map assets therefore remain gated on native party and
wave snapshot/restore. This is a compatibility boundary, not a claim that the
requested visual node differences were deferred: all nine Episode 1 nodes now
select distinct or element-specific collision-free dressing immediately.
