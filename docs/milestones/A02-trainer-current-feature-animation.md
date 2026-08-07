# A02 — Trainer Current-Feature Animation Integration

## Objective

Animate only the `BP_Trainer` behavior that already exists: idle/movement,
shared Q/E/R command issuing, cooldown-accepted LMB/RMB visuals, nonlethal hit,
and lethal defeat. Use the local Manny/Quinn inventory as the source and keep
the custom 41-bone Trainer Skeleton as the runtime owner.

## Complexity

`complex` — source and target Skeletons differ, a retarget foundation is a
barrier for every downstream state, and several one-shots must preserve proven
gameplay execution order.

## Decisions

- D-0025: local Manny/Quinn retarget source, one shared Q/E/R gesture, distinct
  accepted-input Skill1/Skill2 visuals, and existing hit/defeat callsites only.
- The two generic Tripo source clips remain unmodified and unused at runtime.
- CharacterMovement remains the sole movement authority; root motion is off.

## Progress Log

### 2026-08-07 — actual visible playback path implemented (compile gate open)

- Live graph inspection disproved the earlier implementation assumption:
  `ABP_Trainer160.AnimGraph` contained only an unconnected Output Pose,
  `EventGraph` contained two unconnected nodes, and the Blueprint had no
  variables. Assigning its `AnimClass` could therefore compile while producing
  no locomotion.
- Unreal MCP-created Sequence Player and DefaultSlot nodes were transient and
  disappeared after compile/save. D-0036 therefore replaces the unavailable
  graph path with a functionality-first event-driven SingleNode contract.
- Added `DA_TrainerAnimationProfile` with all eight exact Trainer animations
  and exactly one configured `TamerAnimationDriver` component on `BP_Trainer`.
  The driver has Tick disabled, binds `ACharacter::OnCharacterMovementUpdated`
  for Idle/Move, resumes locomotion after timed nonterminal one-shots, and
  holds terminal Death.
- Persisted Blueprint wiring preserves the existing gameplay branches:
  Q/E/R `IssueCommand → PlayCommand`; cooldown-ready Skill1/2 only; nonlethal
  `PlayHit`; and `EnterTrainerDefeat → PlayDeath` before the existing movement,
  collision, feedback, 1.5-second delay, and hide chain.
- `ABP_Trainer160` and `BP_Trainer` warnings-as-errors compilation returned
  success; targeted asset save returned `true`; exact pin reinspection and
  `git diff --check` pass. Final fix-only review: `APPROVE - no findings`.
- External UBT attempted after the source change exited `1` before product
  compilation: `Unable to build while Live Coding is active`. This was an
  environment/mode block, not a product compile result.
- The owner then triggered Editor Live Coding at 18:22 KST. Editor log evidence:
  `Starting Live Coding compile` → `Reload/Re-instancing Complete: 1 package
  changed, 1 class changed, 9 classes unchanged, 12 enums unchanged, 9
  scriptstructs unchanged, 29 functions remapped` → `Live coding succeeded`.
  This satisfies the milestone's Editor compile gate. Its warning that data
  type changes may affect packaging is retained as a cold UBT/package
  compatibility item, not counted as a compile failure. Human PIE is still
  open under D-0030, so A02 remains `IN PROGRESS`.

Implementation commits: `4c2e79f`, `201ffa0`, `712a77d`, `b2f5717`.

Compatibility closure (D-0035):

| Contract | Closure |
|---|---|
| Existing gameplay | Q/E/R enum/target and `IssueCommand` stay first; skill cooldown False paths remain empty; lethal and nonlethal damage remain exclusive |
| Movement/root motion | CharacterMovement remains authoritative; the driver reads velocity only from its movement-update event and enables no root motion |
| Blueprint/native API | Existing `Play*` reflected signatures are unchanged; one component and one profile are configured on the Trainer CDO |
| Runtime lifecycle | No Tick/input/health/world scan; replacing the same timer prevents overlapping nonterminal resumes; Death blocks further playback |
| Data growth | All animation choices live in one Profile asset; missing Profile references are automatic audit failures |
| Editor layout | New call nodes are placed after existing accepted branches and exact persisted pins were re-inspected; no prior gameplay node was moved onto another node |
| Human visibility | Idle/Move/action/death appearance and retarget quality remain explicitly open under D-0030 |

Compile evidence head: `5f53dbf` product ancestry (`b2f5717` implementation),
Editor Live Coding log timestamp `2026-08-07 18:22 KST`.

### 2026-08-07 — runtime Anim Blueprint wiring restored

- A cache-disabled wiring audit proved the eight Animation Sequences were
  playable but `BP_Trainer.CharacterMesh0` had `AnimClass=None`; the sequences
  and `ABP_Trainer160` were still byte-identical to known-good `931f97d`.
- Set `AnimationMode=AnimationBlueprint` and
  `AnimClass=/Game/Tamer/Characters/Trainer/Animations/ABP_Trainer160.ABP_Trainer160_C`,
  compiled `ABP_Trainer160` and `BP_Trainer` with warnings as errors, and saved
  only `BP_Trainer` for this repair.
- Extended `TamerAnimationAudit` with optional `-CharacterClass`. Final hidden,
  cache-disabled audit: `Audited=8 Failed=0`, mesh
  `SK_Trainer160_Visual`, `AnimClass=ABP_Trainer160_C`, exit `0`.
- Whole-project Blueprint compile completed with 0 errors, 0 warnings, and 0
  failed loads. Owner visual/PIE confirmation remains deferred under D-0030.

Evidence candidate: `ccb23f1329166c924dadb82fc4782906a1e4f76b`.

| Command | Exit/result | Log |
|---|---|---|
| `Build.bat UnrealEditor Win64 Development -Project=C:\develop\project_tamer\Unreal\Unreal.uproject -WaitMutex -MaxParallelActions=2` | `0`, `Result: Succeeded` | `C:\Users\user\AppData\Local\Temp\tamer-evidence-ccb23f1\ubt.log` |
| `UnrealEditor-Cmd.exe ... -run=TamerAnimationAudit -Root=/Game/Tamer/Characters/Trainer/Animations -CharacterClass=/Game/Tamer/AI/Characters/BP_Trainer.BP_Trainer_C -NoAssetRegistryCache` | `0`, `Audited=8 Failed=0`, exact Trainer mesh and AnimBP matched | `C:\Users\user\AppData\Local\Temp\tamer-evidence-ccb23f1\animation.log` |
| `UnrealEditor-Cmd.exe ... -run=CompileAllBlueprints -ShowResultsOnly -unattended -nullrhi -nop4 -NoAssetRegistryCache` | `0 errors`, `0 warnings`, `0 failed loads` | `C:\Users\user\AppData\Local\Temp\tamer-evidence-ccb23f1\compile-all-blueprints.log` |

### 2026-08-07 — T-pose root cause and Jump runtime repair

- Rejected the earlier structural-only pass after the owner still saw a
  T-pose. Direct rig inspection found the source Retarget Root unset and five
  accumulated default-op stacks (25 ops). The saved foundation is now source
  `pelvis` → target `Hip` with exactly one five-op stack: `Pelvis Motion`,
  `FK Chains`, `Run IK Rig`, `Root Motion`, `Remap Curves`.
- The idempotent retarget script normalizes that foundation, binds the exact
  source/target rigs and meshes, and overwrites all eight canonical outputs,
  including Jump. Commit `d62ff5f` records the repaired rig, retargeter, and
  eight regenerated sequences.
- Runtime commit `9176ffe` loads Jump and binds movement-mode/landed delegates;
  `01175f8` closes the already-falling initialization and airborne locomotion
  race. Falling plays Jump once, landing resumes Idle/Move, and Death remains
  terminal.
- Hardened audit compares sequence transforms to the target Skeleton's actual
  reference local transforms. Cache-disabled result: eight target sequences,
  41 tracks each, zero unresolved tracks, reference-different transforms,
  `Audited=8 Failed=0`, exact one SCS driver and exact profile.
- Independent pose evaluation at each clip midpoint found 21–23 rotated bones
  relative to reference pose: Idle 22, Jump 23, Death 23. This closes the old
  empty/reference-only evidence hole without claiming the still-deferred human
  visual gate.

| Command | Exit/result | Log |
|---|---|---|
| hidden `A02_retarget_anims.py` commandlet | `0`; foundation normalized and all eight outputs overwritten | `C:\Users\user\AppData\Local\Temp\tamer-a02-retarget-final.log` |
| cache-disabled `TamerAnimationAudit` | `0`; `Audited=8 Failed=0` | `C:\Users\user\AppData\Local\Temp\tamer-a02-hardened-audit.log` |
| midpoint pose/foundation evaluation | `0`; `pelvis`, `Hip`, 5 ops; Idle/Jump/Death 22/23/23 rotated bones | `Unreal/Saved/Logs/Unreal.log` at 18:50 KST |
| cold `Build.bat UnrealEditor ... -MaxParallelActions=2` | `0`; `Result: Succeeded` | `C:\Users\user\AppData\Local\Temp\tamer-a02-final-build.log` |
| cache-disabled `CompileAllBlueprints` | `0`; 0 errors, 0 warnings, 0 failed loads | `C:\Users\user\AppData\Local\Temp\tamer-a02-final-compile-bp.log` |

Final read-only review: `APPROVE - no findings`. Human Editor preview and PIE
remain open under D-0030 and are not inferred from these automatic gates.

### 2026-08-07 — Native source 정합화, C++ compile은 아직 미증명

- `Unreal/Source/TamerRuntime`의 `TamerAnimationDriverComponent`(Public/Private)와
  `TamerAnimationBootstrapSubsystem`(Public/Private)을 명시적 `BlueprintCallable`
  event-driven API(`PlayCommand`/`PlaySkill1`/`PlaySkill2`/`PlayHit`/`PlayDeath`/
  `IsDefeated`, `EnsureAnimationDriver`)로 정합화했다. raw input/health/collision/
  reflection/world scan, `Tick`, `SetAnimationMode`, `PlayAnimation` 호출을 모두
  제거하고 `DefaultSlot` 기반 dynamic montage 재생과 defeat terminal guard로
  교체했다.
- Focused 금지-패턴 `rg` 검사 0건, `git diff --check` exit `0`, GPT UE5.8 헤더
  read-only review findings 0건 — native source 정합성 자체는 통과했다.
- 리뷰 시점 base/head 증거는 `4a3d621`이며 작업 트리는 이미 dirty 상태였다(A01/M5
  잔존 변경 + 이번 A02 신규 파일이 공존).
- UBT 실행: `Build.bat UnrealEditor Win64 Development -Project=C:\develop\project_tamer\Unreal\Unreal.uproject -WaitMutex`
  → exit `6`, Windows SDK `10.0.19041.0`을 찾지 못해 제품 컴파일 이전 단계에서
  실패했다. **C++ 컴파일은 아직 증명되지 않았다.**
- Blueprint 배선, Blueprint compile, `[사람·Editor preview]`, `[사람·PIE]` 중
  어느 것도 아직 수행되지 않았다. A02는 여전히 `IN PROGRESS`이며 milestone 완료를
  주장하지 않는다.
- 다음 게이트(이 시점 기준, 아래 재시도로 대체됨): SDK/툴체인 복구 → clean
  compile 재시도 → 얇은 BP event-call 배선(위 helper 함수 호출) 및 Blueprint
  compile → owner preview/PIE. C05는 A02 이후이며 사람이 저장해야 하는
  canonical Enum/Struct schema asset 부재로 여전히 막혀 있다.

### 2026-08-07 (재시도) — UBT clean compile 성공, module load/BP는 아직 미증명

- 위 실패 시도(exit `6`, SDK `10.0.19041.0` 못 찾음)를 대체하지 않고 그 뒤에
  재시도한 hidden `Build.bat UnrealEditor Win64 Development
  -Project=C:\develop\project_tamer\Unreal\Unreal.uproject -WaitMutex`는
  exit `0`으로 성공했다. stdout은
  `C:\Users\user\AppData\Local\Temp\tamer-a02-ubt-20260807.out.log`에
  기록되었고 stderr는 비어 있었다.
- 로그는 `TamerRuntime.cpp`, `TamerAnimationBootstrapSubsystem.cpp`,
  `TamerAnimationDriverComponent.cpp`, `Module.TamerRuntime.gen.cpp` compile과
  `UnrealEditor-TamerRuntime.lib`/`.dll` link, `WriteMetadata`를 모두
  기록했으며 `Result: Succeeded`, `Total execution time: 81.05 seconds`다.
  툴체인은 MSVC `14.44.35228`, Windows SDK `10.0.26100.0`이다 — 이전 시도가
  찾지 못했던 `10.0.19041.0`이 아니라 다른 유효 SDK로 해결됐다.
- GPT read-only review가 산출물
  `C:\develop\project_tamer\Unreal\Binaries\Win64\UnrealEditor-TamerRuntime.dll`과
  lib/PDB/module 메타데이터를 확인했고 컴파일 관련 findings는 0건이었다.
  로그의 `[Upgrade]` 메시지는 `BuildSettingsVersion` 호환성 안내이며 컴파일
  에러가 아니다. Source review도 findings 0건을 유지한다.
- **C++ 컴파일 자체는 이제 증명됐다.** 그러나 module load, reflected Blueprint
  노드 노출, ABP/BP 배선, Blueprint compile/save, `[사람·Editor preview]`,
  `[사람·PIE]`는 아직 어느 것도 증명되지 않았다. A02는 여전히 `IN PROGRESS`이며
  milestone 완료를 주장하지 않는다.
- 다음 게이트: Unreal Editor를 열어 `TamerRuntime` 모듈 로드와 native
  `BlueprintCallable` 노드 노출을 확인(검증 크기 owner 작업, 아래 QA 문서 참고)
  → 얇은 BP event-call 배선 → Blueprint compile/save → owner Editor preview
  → owner PIE. C05는 A02 이후이며 사람이 저장해야 하는 canonical Enum/Struct
  schema asset 부재로 여전히 막혀 있다.

## Owned Paths

- `docs/design/A02-trainer-current-feature-animation.md`
- `docs/milestones/A02-trainer-current-feature-animation.md`
- `Unreal/Content/Tamer/Characters/Trainer/Rigs/**`
- `Unreal/Content/Tamer/Characters/Trainer/Animations/**`
- `Unreal/Content/Tamer/AI/Characters/BP_Trainer.uasset`
- `Unreal/Unreal.uproject`
- `Unreal/Source/TamerRuntime/**`

Do not modify `/Game/Characters/Mannequins/**`, the two imported generic source
Animation Sequences, `BPC_Command`, `BPC_Health`, `BP_WaveManager`, input
assets, `L_TamerLab`, or capsule/movement defaults. D-0027 permits the narrowly
owned `TamerRuntime` native animation driver for this milestone.

## Steps

1. Create source/target IK Rig and IK Retargeter assets, define the humanoid
   chains and target retarget pose, then generate only the required target
   Animation Sequences.
2. Add the `BP_Trainer.bTrainerDefeated` scaffold and
   `PlayTrainerOneShot(Sequence)` helper before authoring the Animation
   Blueprint that consumes that variable.
3. Create target-Skeleton `ABP_Trainer160`, its minimal Idle/Move locomotion
   graph, `DefaultSlot`, and terminal defeat branch.
4. Add one-shot command, Skill1, Skill2, and nonlethal-hit playback while
   preserving their existing Blueprint branches and cooldown/command behavior.
5. Preserve the existing 1.5-second hide path and ensure defeat never returns
   to locomotion.
6. Compile/save, inspect graphs and asset ownership, then hand the owner the
   smallest sequential preview/PIE checks.

## Definition Of Done

1. Command:
   `powershell -NoProfile -Command "$p='Unreal/Content/Tamer/Characters/Trainer/Rigs'; $need=@('IKR_Mannequin.uasset','IKR_Trainer160.uasset','RTG_Mannequin_To_Trainer160.uasset'); foreach($n in $need){if(-not (Test-Path (Join-Path $p $n))){Write-Error \"Missing $n\";exit 1}}; exit 0"`
   Expected: exit `0`; all three exact retarget-foundation assets are saved.
2. Command:
   `powershell -NoProfile -Command "$p='Unreal/Content/Tamer/Characters/Trainer/Animations'; $need=@('AS_Trainer160_Idle.uasset','AS_Trainer160_Move.uasset','AS_Trainer160_Jump.uasset','AS_Trainer160_Command.uasset','AS_Trainer160_Skill1.uasset','AS_Trainer160_Skill2.uasset','AS_Trainer160_Hit.uasset','AS_Trainer160_Death.uasset','ABP_Trainer160.uasset'); foreach($n in $need){if(-not (Test-Path (Join-Path $p $n))){Write-Error \"Missing $n\";exit 1}}; exit 0"`
   Expected: exit `0`; all eight target sequences and the Animation Blueprint
   are saved.
3. Command:
   `powershell -NoProfile -Command "$dirty=git status --short -- 'Unreal/Content/Characters/Mannequins'; if($dirty){$dirty;exit 1}; exit 0"`
   Expected: exit `0`, output empty; no source mannequin asset changed.
4. Unreal MCP calls:
   `compile_blueprint('/Game/Tamer/Characters/Trainer/Animations/ABP_Trainer160', warnings_as_errors=true)` and
   `compile_blueprint('/Game/Tamer/AI/Characters/BP_Trainer', warnings_as_errors=true)`.
   Expected: both succeed with zero errors/warnings; targeted `save_assets`
   returns `true`.
5. Unreal MCP inspection:
   `BP_Trainer.Mesh.SkeletalMeshAsset=/Game/Tamer/Characters/Trainer/SK_Trainer160_Visual`,
   `AnimClass=ABP_Trainer160_C`, existing relative transform and movement/capsule
   defaults unchanged. Target sequences use `SK_Trainer160_Visual_Skeleton`
   and root motion is disabled.
6. Unreal graph inspection: Q/E/R retain their exact existing `IssueCommand`
   calls and additionally share one command visual; LMB/RMB play distinct
   visuals only from the existing accepted/cooldown-ready branches; nonlethal
   damage plays hit; lethal damage enters defeat without also playing hit.
7. Before PIE command:
   `powershell -NoProfile -Command "$log='Unreal/Saved/Logs/Unreal.log'; if(-not (Test-Path $log)){exit 1}; (Get-Content $log).Count | Set-Content 'Unreal/Saved/Logs/A02-pie-line.offset'; exit 0"`
   After PIE command:
   `powershell -NoProfile -Command "$log='Unreal/Saved/Logs/Unreal.log'; $off='Unreal/Saved/Logs/A02-pie-line.offset'; if(-not (Test-Path $log) -or -not (Test-Path $off)){exit 1}; $n=[int](Get-Content $off); $bad=(Get-Content $log | Select-Object -Skip $n) | Select-String -Pattern 'Blueprint Runtime Error|Accessed None|Compiler Error'; if($bad){$bad;exit 1}; exit 0"`
   Expected: both exit `0`; only the fresh A02 PIE segment is scanned and has
   no matching runtime/compiler error.
8. PowerShell path-allowlist inspection:
   `git status --short`
   Expected: A02-created changes are limited to the exact files listed by
   `docs/design/A02-trainer-current-feature-animation.md`; pre-existing dirty
   files are compared against the recorded preflight baseline.
9. `[사람·Editor preview]` Preview the retargeted idle, move, command, Skill1,
   Skill2, hit, and death clips. Expected: no inverted limbs, explosive pose,
   severe foot offset, or translation drift.
10. `[사람·PIE]` Stationary Trainer idles; WASD transitions to movement and
   back; Q/E/R visibly share one gesture while their existing commands still
   work; cooldown-ready LMB/RMB each play once and cooldown presses do not
   replay; nonlethal damage plays hit; lethal damage plays death and still
   hides after about 1.5 seconds. Expected: no T-pose, root-motion drift,
   runtime error, or regression to the D-0022 selected/all-party behavior.

## Preflight Baseline Requirement

Before the first A02 product mutation, record the current `BP_Trainer.uasset`
SHA-256, file size/time, warnings-as-errors compile result, and graph evidence
for Q/E/R, cooldown-ready Skill1/2, damage, and defeat. The worktree is already
dirty; `git status` alone cannot distinguish the established A01/M5 baseline
from A02 changes.

## Non-Goals

- New skill effects, animation notifies for impact timing, weapon
  combat, facial animation, bespoke Q/E/R clips, or external animation packs.
- Replacing or editing the existing mannequin source assets or `ABP_Unarmed`.
