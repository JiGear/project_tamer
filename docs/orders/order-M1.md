# Codex Order — M1 Trainer Core (C++)

Dispatch: `gpt-5.6-terra`, effort `medium`, `--write`, `--cwd` = repo root
(`C:\develop\project_Tamer`). This is the FIRST dev order.

## Prerequisite (must be true before dispatch)
A human has created the Unreal C++ project at `Tamer/` (`Tamer/Tamer.uproject`
with a C++ module `Tamer` and `Tamer/Source/Tamer/`). **Do NOT create the
.uproject or run the editor** — if `Tamer/Source/Tamer/` is missing, stop and
report "project not initialized". Verify with `git status --porcelain` and by
listing `Tamer/Source/`.

## Role & boundary
You author **C++ only**, under `Tamer/Source/Tamer/**`, plus `Tamer/Source/Tamer/
Tamer.Build.cs`. You do NOT create or edit editor assets (BP/BT/BB/anim/input/
widgets) — a human wires those to your classes. Expose everything they must set
as `UPROPERTY(EditAnywhere/EditDefaultsOnly)`. Never hardcode asset paths.

## Source of truth (read these first)
Read `docs/plan/spec-M0-M1.md` (sections **M0-C1** and **M1-C1 … M1-C5**) and
skim `docs/plan/course-map.md` for context. Implement exactly those `[C++]`
specs. If a detail is unspecified, choose the simplest UE5.4-idiomatic option
and note it in your report.

## Deliverables (classes to create)
1. `DebugHelper.h` — `namespace Debug { void Print(const FString&, const FColor& = FColor::White, int32 Key=-1); }` using `GEngine->AddOnScreenDebugMessage`.
2. `ATamerGameMode : AGameModeBase`, `ATamerPlayerController : APlayerController` (thin); GameMode sets default pawn/controller.
3. `ATamerCharacter : ACharacter` — `USpringArmComponent` + `UCameraComponent` (shoulder view), movement config, Enhanced Input setup (add IMC via `UEnhancedInputLocalPlayerSubsystem`), bindings for Move/Look/Attack/LockOn. Tunables as `UPROPERTY`.
4. `UTamerInputConfig : UDataAsset` holding `UInputAction*` for Move/Look/Attack/LockOn; `UPROPERTY UInputMappingContext* DefaultIMC` on the character.
5. `UTamerAnimInstance : UAnimInstance` — expose `GroundSpeed`, `bIsFalling`, `bShouldMove` (BlueprintReadOnly).
6. `ULockOnComponent : UActorComponent` + interface `ITargetable { FVector GetLockOnPoint() const; }` — toggle, get/nearest target (cone + LOS + screen-center), interp controller to target, strafe/walk-speed while locked, auto-clear, switch target, marker widget toggle. Tunables as `UPROPERTY`.
7. Lightweight combat on `ATamerCharacter` (or a `UCombatComponent`): attack montage play, sphere hit-trace during a `UAnimNotifyState` `UMeleeHitWindow`, `LaunchCharacter` knockback, hit-stop (global or per-actor time dilation restored by real-time timer), camera-shake (`ClientStartCameraShake`), hit sound + Niagara hooks. Interface `IHittable { void ReceiveHit(FVector FromDir); }`. All tunables `UPROPERTY(EditAnywhere)`. NO GAS yet (feel-first).

## Build.cs
Update `Tamer.Build.cs` PublicDependencyModuleNames to include: `EnhancedInput`,
`UMG`, `Niagara`, `MotionWarping`, `AIModule`, `GameplayTasks` (add only what
compiles; AIModule/MotionWarping are for later milestones but safe to add).

## Windows write-bug clause (REQUIRED)
If your file-editing tool fails with "Failed to write file" (known codex-on-
Windows bug), write the file with PowerShell instead:
`Set-Content -LiteralPath <path> -Value @'…'@` (single-quoted here-string,
closing `'@` at column 0). Keep and report the list of files you wrote.

## Gate (run by the human / main session, NOT you)
Codex cannot build UE (`spawn EPERM`). Do not attempt to compile. The main
session verifies: UE compiles clean (Live Coding / UnrealBuildTool), 0 errors.

## Report
List every file created/modified (from `git -C . status --porcelain` on
`Tamer/Source/**`). State assumptions made and anything the human must wire in
the editor (which `UPROPERTY` slots map to which assets).
