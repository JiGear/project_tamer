# Spec — M0 Setup & M1 Core Movement/Game-Feel (DRAFT / 검토용)

> Two columns per feature:
> - **[C++] Codex order** — English, hand to Codex (`gpt-5.6-terra, medium`).
> - **[EDITOR] 사람 작업** — Korean manual: 무엇 / 왜 / 방법(키·클릭 단위).
>
> Feel-tuning items are explicitly marked **[사람·PIE]** (only a human in Play-In-
> Editor can sign these off). Engine: Unreal Engine 5.4+.

---

# M0 — Project Setup

DoD: PIE에서 Paragon 캐릭터가 아레나 위를 걷는다(placeholder). 컴파일 0 에러.

## [EDITOR] M0-H1 · C++ 프로젝트 생성
- **무엇**: 빈 C++ 프로젝트를 만든다 (코드명 `Tamer`).
- **왜**: Codex가 C++ 클래스를 넣을 그릇. Blueprint-only면 Codex가 작업 못 함.
- **방법**:
  1. Epic Games Launcher → Unreal Engine 5.4+ 실행.
  2. Games → **Blank**, **C++** 탭 선택(Blueprint 아님), Starter Content 끔,
     품질 Scalable, 이름 `Tamer`, 위치는 이 저장소 밖(예: `C:\UE\Tamer`).
     프로젝트 파일은 무거워 git엔 소스/Config만 넣는다(→ M0-H6).
  3. Create. 컴파일 후 에디터가 열리면 OK.

## [EDITOR] M0-H2 · 필수 플러그인 켜기
- **무엇**: GAS·Motion Warping·Niagara 등 켜기.
- **왜**: 뒤 마일스톤(능력·모션워핑·이펙트)이 이 플러그인에 의존.
- **방법**: Edit → Plugins. 검색해서 체크 → 재시작:
  - **Gameplay Abilities** (GAS. 켠 뒤 재시작 필수)
  - **Motion Warping**
  - **Niagara** (기본 켜져 있음, 확인만)
  - Enhanced Input 은 UE5 기본 활성 — 확인만.

## [EDITOR] M0-H3 · Paragon 더미 에셋 추가
- **무엇**: 무료 Paragon 팩을 프로젝트에 넣는다.
- **왜**: 캐릭터/애니 더미. 직접 모델링 0.
- **방법**:
  1. Fab(구 마켓플레이스)에서 `Paragon` 검색 → 트레이너용 휴먼 히어로 1,
     `Paragon: Minions`, 큰 히어로(보스용) 1 을 라이브러리에 추가(무료).
  2. Epic Launcher → Library → Vault → 각 팩 **Add to project** → `Tamer` 선택.
  3. 콘텐츠 브라우저에 `ParagonXXX` 폴더가 생기면 OK.

## [EDITOR] M0-H4 · 테스트 아레나 맵
- **무엇**: 원형 바닥 하나짜리 레벨.
- **왜**: 레벨 디자인 비용 0. 전투 감각만 본다.
- **방법**:
  1. File → New Level → Basic. `Content/Maps/L_Arena` 로 저장.
  2. 바닥: Cube 하나를 Scale (30,30,1)로 눌러 원형 대신 넓은 판으로 사용
     (원형이 필요하면 Cylinder). Nav 위해 평평하게.
  3. Place Actors 패널에서 **Nav Mesh Bounds Volume** 배치 → 바닥 전체 덮게
     Scale. `P` 키를 누르면 초록색 내비 영역이 보인다(안 보이면 크기 확대).
     - **왜 P**: 몬스터 AI가 걸어다닐 영역(NavMesh) 시각화 토글.
  4. Directional Light + Sky Atmosphere 는 기본 맵에 이미 있음.

## [C++] M0-C1 · Game module + PlayerController/GameMode skeleton
```
Create C++ classes:
- ATamerGameMode : AGameModeBase  (sets DefaultPawn = ATamerCharacter later)
- ATamerPlayerController : APlayerController (empty for now)
- A DebugHelper header (namespace Debug { Print(FString, FColor) using
  GEngine->AddOnScreenDebugMessage }) — mirrors course "Debug helper".
Wire the GameMode's default classes. Keep ATamerCharacter as a forward stub;
M1 fills it. Build must be clean.
```

## [EDITOR] M0-H5 · GameMode를 맵에 적용
- **무엇**: 이 맵이 `ATamerGameMode`를 쓰게 한다.
- **왜**: 플레이 시작 시 우리 폰/컨트롤러가 스폰되도록.
- **방법**: World Settings 패널(Window→World Settings) → GameMode Override →
  `TamerGameMode` 선택.

## [EDITOR] M0-H6 · git 위생
- **무엇**: UE 프로젝트에서 소스/설정만 버전관리.
- **왜**: `Binaries/`,`Intermediate/`,`Saved/`,`DerivedDataCache/` 는 거대·생성물.
- **방법**: 프로젝트 루트에 표준 UE `.gitignore` 사용
  (Binaries/Intermediate/Saved/DerivedDataCache/.vs 제외). `Source/`,`Config/`,
  `Content/`(에셋), `*.uproject` 만 커밋. Paragon 원본은 용량 크니 커밋 정책은
  검토 때 결정(보통 Content는 커밋하되 대용량은 별도).

---

# M1 — Core Movement & Game-Feel

DoD(사람 검증): PIE에서 (1) 이동·카메라가 3인칭으로 자연스럽고, (2) 락온
토글 시 대상이 화면 중앙에 물리며, (3) 공격 히트 순간 짧은 정지 + 넉백 +
카메라 흔들림이 "느껴진다". 컴파일 0 에러.

> 감각(2)(3)은 **[사람·PIE]** 최종 판정. 코드는 훅과 노출 변수만 제공.

## Feature 1 — 트레이너 캐릭터 + 3인칭 카메라

### [C++] M1-C1 · ATamerCharacter with SpringArm+Camera
```
ATamerCharacter : ACharacter
- Components: USpringArmComponent* CameraBoom (attached to RootComponent,
  bUsePawnControlRotation=true, TargetArmLength≈300, SocketOffset≈(0,50,60)
  for a slight shoulder offset), UCameraComponent* FollowCamera on the boom
  (bUsePawnControlRotation=false).
- bUseControllerRotationYaw/Pitch/Roll = false.
- GetCharacterMovement(): bOrientRotationToMovement=true,
  RotationRate=(0,500,0), reasonable MaxWalkSpeed (~500).
- UPROPERTY EditAnywhere on TargetArmLength, SocketOffset, WalkSpeed so the
  human can tune in BP/details.
Expose nothing GAS yet (feel-first — see course-map sequencing note).
```

### [EDITOR] M1-H1 · 캐릭터 BP + Paragon 메시 장착
- **무엇**: `ATamerCharacter`를 상속한 Blueprint `BP_Trainer`를 만들고 Paragon
  스켈레탈 메시를 붙인다.
- **왜**: C++ 클래스는 로직만. 실제 메시·애니는 에셋이라 에디터에서 연결.
- **방법**:
  1. 콘텐츠 브라우저 우클릭 → Blueprint Class → 상단 검색에 `TamerCharacter`
     → 선택. 이름 `BP_Trainer`, 위치 `Content/Blueprints/`.
  2. `BP_Trainer` 더블클릭 → 좌측 Components 트리에서 **Mesh(상속됨)** 선택 →
     Details의 **Skeletal Mesh** 에 Paragon 히어로 메시 지정.
  3. Mesh의 Transform: Location Z ≈ -90, Rotation Yaw -90 (UE 표준: 캡슐
     발끝 맞추고 정면을 +X로). 캡슐 안에 발이 오도록 조정.
  4. **Anim Class** 는 M1-H4에서 만든 AnimBP로 나중에 지정.
  5. Compile·Save.
- **[사람·PIE]** GameMode의 Default Pawn을 `BP_Trainer`로 바꾸고(또는 맵에
  배치 + Auto Possess Player 0) PIE → 캐릭터가 서 있는지 확인.

## Feature 2 — Enhanced Input (이동/시점)

### [EDITOR] M1-H2 · 입력 에셋 만들기 (IMC + IA)
- **무엇**: 키를 게임 액션에 연결하는 Enhanced Input 에셋들.
- **왜**: UE5는 코드 하드코딩 대신 에셋으로 입력 매핑 → 리매핑·확장이 쉽고,
  Codex가 짠 바인딩 C++가 이 에셋들을 참조.
- **방법**:
  1. 콘텐츠 브라우저 우클릭 → **Input → Input Mapping Context**, 이름 `IMC_Default`.
  2. 우클릭 → Input → **Input Action** 4개:
     - `IA_Move` — Value Type: **Axis2D (Vector2D)**
     - `IA_Look` — Value Type: **Axis2D**
     - `IA_Attack` — Value Type: **Digital (bool)**
     - `IA_LockOn` — Value Type: **Digital (bool)**
  3. `IMC_Default` 열기 → **Mappings +** 로 각 IA 등록하고 키 지정:
     - `IA_Move` ← W,S,A,D. 각 키에 Modifier 추가:
       · W: 없음(위=+Y) / S: **Negate** / A: **Negate** + **Swizzle Input Axis
       Values(YXZ)** / D: **Swizzle(YXZ)**. (course "Input binding" 참고)
       · 게임패드 Left Thumbstick 도 추가.
     - `IA_Look` ← **Mouse XY 2D-Axis**, 게임패드 Right Thumbstick.
     - `IA_Attack` ← **Left Mouse Button**.
     - `IA_LockOn` ← **Middle Mouse Button**(휠 클릭).
  4. Save.

### [C++] M1-C2 · Input config data asset + binding
```
- UDataAsset subclass UTamerInputConfig holding TObjectPtr<UInputAction> for
  Move, Look, Attack, LockOn (mirrors course "Input config data asset").
- In ATamerCharacter::SetupPlayerInputComponent: cast to UEnhancedInputComponent,
  add IMC via UEnhancedInputLocalPlayerSubsystem in PawnClientRestart/BeginPlay.
  Bind: Move→movement (AddMovementInput using control-rotation yaw basis),
  Look→AddController Yaw/Pitch, Attack→Input_Attack(), LockOn→Input_LockOn().
- UPROPERTY EditDefaultsOnly UTamerInputConfig* InputConfig; UInputMappingContext*
  DefaultIMC. Human assigns the assets in BP defaults.
```

### [EDITOR] M1-H3 · 입력 에셋을 BP에 연결
- **무엇**: `BP_Trainer` Details에서 InputConfig/DefaultIMC 슬롯에 위 에셋 지정.
- **왜**: 코드가 참조하는 에셋 포인터를 실제 에셋에 바인딩.
- **방법**: `BP_Trainer` → Class Defaults → `Default IMC` = `IMC_Default`,
  `Input Config` = 만든 데이터에셋(먼저 데이터에셋 인스턴스 생성:
  우클릭→Miscellaneous→Data Asset→`TamerInputConfig`→각 IA 채우기). Compile.
- **[사람·PIE]** PIE에서 WASD 이동·마우스 시점 확인.

## Feature 3 — 로코모션 애니메이션

### [C++] M1-C3 · Anim instance base (optional thin)
```
UTamerAnimInstance : UAnimInstance
- NativeUpdateAnimation: cache GroundSpeed (velocity.Size2D), bIsFalling,
  bShouldMove. Expose as UPROPERTY BlueprintReadOnly for the AnimBP graph.
(Thin C++; the state machine itself is authored in the AnimBP — editor.)
```

### [EDITOR] M1-H4 · AnimBP (Idle/Walk/Run BlendSpace)
- **무엇**: 속도에 따라 Idle↔Walk↔Run 을 섞는 Animation Blueprint.
- **왜**: 캐릭터가 서고 걷는 걸 보이게. 락온 시 스트레이프 포즈는 M1 후반.
- **방법**:
  1. Paragon 히어로 스켈레톤 우클릭 → **Blend Space 1D** 생성 `BS_Locomotion`
     (Horizontal Axis: Speed 0~500). 0=Idle, 중간=Walk, 끝=Run 애니 배치.
  2. 우클릭 → Animation → **Animation Blueprint**, 부모 클래스 `TamerAnimInstance`,
     타깃 스켈레톤 = Paragon 히어로. 이름 `ABP_Trainer`.
  3. AnimGraph: State Machine 하나 → **Locomotion** 스테이트에서 `BS_Locomotion`
     에 `GroundSpeed`(C++가 노출한 변수) 연결. Output Pose 로.
  4. `BP_Trainer` → Mesh → **Anim Class = ABP_Trainer** 지정. Compile.
- **[사람·PIE]** 걸을 때 애니 전환 확인.

## Feature 4 — 기본 공격 + 히트 (feel의 핵심)

### [C++] M1-C4 · Lightweight attack + hit trace + game-feel hooks
```
On ATamerCharacter (feel-first, NO GAS yet):
- Input_Attack(): if not already attacking, play AttackMontage
  (UPROPERTY UAnimMontage* AttackMontage) and set bAttacking; clear on montage
  end/blend-out.
- Melee hit window driven by AnimNotifyState (see M1-H5): during the window,
  sphere-sweep in front (UKismetSystemLibrary::SphereTraceMulti or a weapon-
  socket sweep). On first valid hit target this swing:
    · ApplyKnockback: target->LaunchCharacter( (dir)*KnockbackStrength, true, true )
      (target must be ACharacter; for now hit dummies are Paragon chars).
    · TriggerHitStop(): set global time dilation low (e.g. 0.05) for HitStopSeconds
      real-time via a timer that restores 1.0. Prefer per-actor CustomTimeDilation
      on attacker+target if you don't want the whole world to freeze — expose a
      bool bGlobalHitStop.
    · Play camera shake: PlayerController->ClientStartCameraShake(HitShakeClass).
    · Play hit sound + spawn hit VFX at impact (UGameplayStatics).
- UPROPERTY EditAnywhere: KnockbackStrength, HitStopSeconds, HitStopScale,
  TSubclassOf<UCameraShakeBase> HitShakeClass, USoundBase* HitSound,
  UNiagaraSystem* HitVFX, float TraceRadius. ALL tunable by the human.
- Provide an interface IHittable{ ReceiveHit(FVector FromDir) } so later monsters
  react; for M1 hitting a dummy that just gets launched is enough.
```
> 시간 지연 주의: 히트스톱을 실시간으로 복구하려면 타이머를 `bMaxOncePerFrame`
> 아닌 실제 시간 기준으로. Global time dilation 사용 시 애님/이동 전부 멈추므로
> 짧게(0.03~0.08s). course "Hit pause" 강의와 동일 개념.

### [EDITOR] M1-H5 · 공격 몽타주 + 히트 윈도우 노티파이
- **무엇**: Paragon 공격 애니로 **Anim Montage** 를 만들고, 타격 판정 구간을
  **AnimNotifyState** 로 표시.
- **왜**: "언제 데미지 판정을 켜고 끌지"를 애니 타임라인에 박아, 코드가 그
  구간에만 트레이스하게. 손맛의 타이밍이 여기서 결정.
- **방법**:
  1. Paragon 공격 애니(예: `Primary_Attack_A`) 우클릭 → **Create → Create
     AnimMontage**, 이름 `AM_Attack_Light`.
  2. 몽타주 열기 → 하단 Notifies 트랙 우클릭 → **Add Notify State → (직접 만든)
     `MeleeHitWindow`** 를, 칼이 실제로 지나가는 프레임 구간(예: 0.25s~0.45s)에
     드래그로 배치.
     · `MeleeHitWindow` 노티파이스테이트는 C++로 `UAnimNotifyState` 상속해
       NotifyBegin→캐릭터의 히트윈도우 on, NotifyEnd→off (M1-C4가 참조).
  3. Save. `BP_Trainer` → AttackMontage 슬롯에 `AM_Attack_Light` 지정.
  4. AnimBP AnimGraph에 **Slot 'DefaultSlot'** 노드가 로코모션과 Output 사이에
     있어야 몽타주가 재생됨(없으면 추가).
- **[사람·PIE]** 좌클릭 → 공격 애니 재생 확인(아직 히트 대상 없으면 헛스윙 OK).

### [EDITOR] M1-H6 · 카메라 셰이크 / 히트 VFX / 사운드 에셋
- **무엇**: 히트 순간 재생할 카메라 흔들림·파티클·사운드 에셋 준비.
- **왜**: 코드는 "재생"만 호출. 실제 셰이크 강도/파티클/소리는 에셋이라 사람이.
- **방법**:
  1. 우클릭 → Blueprint Class → **LegacyCameraShake**(또는 CameraShakeBase)
     → `CS_Hit`. Oscillation 값(Loc/Rot amplitude·frequency)·Duration(0.1~0.2s)
     소량 설정. `BP_Trainer` HitShakeClass 에 지정.
  2. 히트 VFX: Paragon/Starter의 임팩트 Niagara 하나를 HitVFX 슬롯에.
     (없으면 임시로 기본 스파크.)
  3. 히트 사운드: 임의 타격음 하나를 HitSound 슬롯에.
- **[사람·PIE] ★게임필 핵심**: 더미(Paragon 캐릭터)를 아레나에 두고 좌클릭으로
  때리며 **HitStopScale·HitStopSeconds·KnockbackStrength·CS_Hit 강도** 를
  "짧고 묵직하게" 반복 튜닝. 이 감각이 M1의 성패(전체 게임필 80%).

## Feature 5 — 락온 (3인칭 타겟 잠금)

> course §6 "Target lock" 서브섹션을 거의 그대로. Tamer 필수.

### [C++] M1-C5 · LockOn component/ability
```
ULockOnComponent : UActorComponent (on ATamerCharacter)
- ToggleLockOn(): if locked → clear. Else GetAvailableTargets():
  sphere overlap radius R around player, filter actors implementing
  ITargetable, keep those within the camera-facing cone (dot(camForward,
  toTarget) > CosMaxAngle) and with line-of-sight; pick GetNearestTarget()
  = closest to screen center (max dot). Set CurrentTarget.
- While locked (TickComponent or a running task):
    · rotate controller toward CurrentTarget: FRotator look = FindLookAtRotation
      (player, target->GetLockOnPoint()); RInterpTo controller rotation
      (LockOnInterpSpeed).
    · optionally reduce MaxWalkSpeed (LockedWalkSpeed) and set movement to
      strafe (bOrientRotationToMovement=false, bUseControllerRotationYaw=true).
    · draw a lock-on widget at target (WBP_LockOnMarker) — component toggles
      its visibility/position.
    · auto-clear if target dies / exceeds MaxDistance / loses LOS.
- SwitchTarget(float dir): pick next target left/right of current by screen X.
- Interface ITargetable { FVector GetLockOnPoint() const; } implemented by
  monsters/enemies later; for M1 a Paragon dummy with the interface works.
- UPROPERTY: R, CosMaxAngle(store MaxAngleDeg), LockOnInterpSpeed,
  LockedWalkSpeed, MaxDistance, TSubclassOf<UUserWidget> MarkerWidgetClass.
```

### [EDITOR] M1-H7 · 락온 마커 위젯 + 입력 연결 + 더미 타겟
- **무엇**: 락온된 대상 위에 뜨는 조준 마커 위젯을 만들고, 휠클릭을 락온에
  연결하고, 테스트용 더미 타겟을 배치.
- **왜**: 마커는 UI 에셋(에디터). 더미는 락온이 잡을 대상.
- **방법**:
  1. 우클릭 → User Interface → **Widget Blueprint** `WBP_LockOnMarker`.
     캔버스에 작은 조준 이미지(◇) 하나. `BP_Trainer` MarkerWidgetClass 에 지정.
  2. 입력: M1-C2에서 `IA_LockOn`→`ToggleLockOn` 이미 바인딩됨. 타겟 전환을
     쓰려면 마우스 휠 축을 `SwitchTarget` 에 연결(선택).
  3. 더미 타겟: Paragon 캐릭터 BP를 하나 만들어 `ITargetable` 구현(머리 소켓을
     GetLockOnPoint 로) → 아레나에 2~3개 배치.
- **[사람·PIE]** 휠클릭 → 마커가 가까운 더미에 붙고, 이동 시 카메라가 대상
  중심으로 도는지 확인. `LockOnInterpSpeed`·`MaxAngleDeg`·`LockedWalkSpeed`
  를 "부드럽되 끈적이지 않게" 튜닝.

---

## M1 완료 체크리스트 (검토 게이트)
- [ ] 컴파일 0 에러 (Live Coding 또는 UBT).
- [ ] [사람·PIE] WASD+마우스 3인칭 이동/시점 자연스러움.
- [ ] [사람·PIE] 락온 토글·대상 화면중앙 유지·자동 해제 동작.
- [ ] [사람·PIE] 공격 히트 시 히트스톱+넉백+카메라셰이크가 "묵직".
- [ ] 노출 튜닝 변수(Knockback/HitStop/InterpSpeed 등)가 BP Details에서 조절 가능.

## Codex 주문 순서(M1)
C1(캐릭터+카메라) → C2(입력) → C3(anim inst) → C5(락온) 은 병렬 가능,
C4(공격/히트)는 C1 뒤. 각 주문에 "apply_patch 실패 시 PowerShell here-string으로
파일 작성" 클로즈(codex-on-Windows 버그 대응) 포함.
