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

## Owned Paths

- `docs/design/A02-trainer-current-feature-animation.md`
- `docs/milestones/A02-trainer-current-feature-animation.md`
- `Unreal/Content/Tamer/Characters/Trainer/Rigs/**`
- `Unreal/Content/Tamer/Characters/Trainer/Animations/**`
- `Unreal/Content/Tamer/AI/Characters/BP_Trainer.uasset`

Do not modify `/Game/Characters/Mannequins/**`, the two imported generic source
Animation Sequences, `BPC_Command`, `BPC_Health`, `BP_WaveManager`, input
assets, `L_TamerLab`, capsule/movement defaults, or C++.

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
   `powershell -NoProfile -Command "$p='Unreal/Content/Tamer/Characters/Trainer/Animations'; $need=@('AS_Trainer160_Idle.uasset','AS_Trainer160_Move.uasset','AS_Trainer160_Command.uasset','AS_Trainer160_Skill1.uasset','AS_Trainer160_Skill2.uasset','AS_Trainer160_Hit.uasset','AS_Trainer160_Death.uasset','ABP_Trainer160.uasset'); foreach($n in $need){if(-not (Test-Path (Join-Path $p $n))){Write-Error \"Missing $n\";exit 1}}; exit 0"`
   Expected: exit `0`; all seven target sequences and the Animation Blueprint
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

- New skill effects, animation notifies for impact timing, jump/fall, weapon
  combat, facial animation, bespoke Q/E/R clips, or external animation packs.
- Replacing or editing the existing mannequin source assets or `ABP_Unarmed`.
