# Spec — M3 지휘·3마리·패배조건 (배리어) (DRAFT / 검토용)

> 형식: **[C++] Codex 주문서(영어)** + **[EDITOR] 사람 작업(한글 설명서)**.
> 이 마일스톤은 **강의에 없는 Tamer 고유 시스템**(명령·마킹·부활·트레이너=패배)
> 이라 전부 신규 설계. DAG 배리어 — 여기 밀리면 컷리스트 발동.

**DoD**: 3마리를 지휘해 적을 처치할 수 있고, 트레이너 HP 0 시 전투 종료(패배
화면), 죽은 몬스터가 8초 뒤 부활. 컴파일 0 에러.

> **진행 중 판단(보고)**: 배리어를 빨리 작동시키기 위해 M3의 HP/데미지는 우선
> 경량 `UHealthComponent`로 구현합니다(정식 GAS 속성/데미지 파이프라인 = 강의
> §4 는 M3 이후 데미지 수치가 필요할 때 얹음). 사용자가 "강의에 딱 맞출 필요
> 없다"고 하셨고, 게임필/작동 우선 원칙에 부합.

---

## Feature 1 — Health + 트레이너 패배조건

### [C++] M3-C1 · UHealthComponent + 패배 처리
```
UHealthComponent : UActorComponent
- float Health, MaxHealth; ApplyDamage(float, AActor* Instigator);
  FOnDeath delegate (multicast). Clamp; broadcast OnHealthChanged for UI.
- Attach to trainer, monsters, enemies (shared).
- ATamerCharacter: on its HealthComponent OnDeath → ATamerGameMode::EndRun(false).
- ATamerGameMode::EndRun(bool bWin): stop spawns, show End UI (via PlayerController),
  set input mode UI.
```

### [EDITOR] M3-H1 · 패배 화면 + 컴포넌트 부착
- **무엇**: 패배 UI 위젯(강의 §11)과 각 캐릭터 HealthComponent 연결.
- **왜**: 트레이너 사망 = 게임의 숨은 핵심 패배조건. 피드백 화면 필요.
- **방법**:
  1. 우클릭 → User Interface → Widget Blueprint `WBP_Defeat` (검은 배경 +
     "패배" 텍스트 + 재시작 버튼). 애니 페이드인(선택).
  2. `BP_Trainer`, `BP_Monster`, 적 BP 각각 Components +Add → **HealthComponent**.
  3. GameMode 가 EndRun 시 `WBP_Defeat` 를 띄우도록 클래스 지정
     (`WBP_Defeat` 를 GameMode/PlayerController Defaults 슬롯에).
- **[사람·PIE]** 트레이너를 적에게 맞아 HP 0 → 패배 화면 뜨는지 확인.

## Feature 2 — 3마리 파티 + 부활(8초)

### [C++] M3-C2 · UPartyComponent
```
UPartyComponent : UActorComponent (on trainer)
- BeginPlay: spawn PartySize(=3) BP_Monster around trainer (SpawnOffsets),
  set each Team=Allied, keep TArray<AMonsterCharacter*> Party.
- Bind each monster HealthComponent OnDeath → OnMonsterDown(monster):
    · do NOT destroy; play death/dissolve (placeholder), disable collision/AI;
    · start timer ReviveSeconds(=8); on elapse → Revive(monster): teleport near
      trainer, reset Health=Max, re-enable, resume BT.
- UPROPERTY EditAnywhere: PartySize, ReviveSeconds (TUNING #1), SpawnOffsets,
  TSubclassOf<AMonsterCharacter> MonsterClass.
```

### [EDITOR] M3-H2 · 파티/부활 설정 + 부활 VFX
- **무엇**: `BP_Trainer` 에 PartyComponent 붙이고 몬스터 클래스·부활초 지정.
- **방법**:
  1. `BP_Trainer` +Add → **PartyComponent**. Details: MonsterClass=`BP_Monster`,
     PartySize=3, **ReviveSeconds=8**(1순위 튜닝 변수), SpawnOffsets 3개.
  2. 부활 VFX: Paragon/Niagara 임시 이펙트를 부활 지점에 재생(코드 훅 있음).
- **[사람·PIE]** 3마리 스폰·죽음·8초 후 부활 확인. **부활초 감각 튜닝**
  (짧으면 소모품 느낌 없음, 길면 3마리 운용감 죽음).

## Feature 3 — 명령(2 즉발) + 마킹

> 설계: **락온 대상 = 기본 지휘 대상(마크)**. 명령 2개는 즉발(캐스팅 0 —
> ZA의 딜레이 답답함 개선). 마킹은 세부 지휘용 우선순위 태그.

### [C++] M3-C3 · UCommandComponent + 마킹
```
UCommandComponent : UActorComponent (on trainer)
- IssueAttack(): CommandTarget = MarkedActor ? MarkedActor : LockOnComponent
  ->CurrentTarget. For each Party monster BB: set CommandState=AttackTarget,
  CommandTarget=that. INSTANT — direct BB write, no cast/cooldown.
- IssueRegroup(): each monster BB CommandState=Follow (monsters MoveTo trainer).
- SetMark(): MarkedActor = LockOnComponent->CurrentTarget; each monster BB
  MarkedActor=that (used as target priority even without a command).
- ClearCommand()/timeout optional: AttackTarget auto-reverts to FreeHunt when the
  target dies.
- Only TWO command inputs by design; finer direction goes through marking.
```

### [C++] M3-C4 · BT/BB 를 지휘-인지형으로 확장
```
- Blackboard add: CommandState : Enum(ETamerCommand{FreeHunt,AttackTarget,Follow}),
  CommandTarget : Object(Actor), MarkedActor : Object(Actor).
- UBTService_UpdateTarget priority:
    if CommandState==AttackTarget && CommandTarget valid → TargetActor=CommandTarget
    else if MarkedActor valid & perceived → TargetActor=MarkedActor
    else → nearest perceived hostile.
- Follow branch handled in BT (below).
```

### [EDITOR] M3-H3 · 명령 입력·UI + BT 지휘 가지
- **무엇**: 명령/마킹 입력 액션, 명령 UI, BT 최상위 지휘 분기.
- **방법**:
  1. 입력: `IA_CmdAttack`(키 **Q**), `IA_CmdRegroup`(키 **E**), `IA_Mark`(키 **R**
     또는 락온과 통합) 생성 → `IMC_Default` 매핑. C++ 바인딩은 M3-C3 참조.
  2. BB `BB_Monster` 에 키 추가: `CommandState`(Enum, `ETamerCommand`),
     `CommandTarget`(Object/Actor), `MarkedActor`(Object/Actor).
  3. `BT_Monster` 최상위를 **Selector(지휘 우선)** 로 재구성:
     - 가지1 **Follow**: Decorator Blackboard `CommandState == Follow` →
       **Move To** `SelfActor의 트레이너`(트레이너 참조 BB키 `Trainer` 추가) .
     - 가지2 **AttackTarget/FreeHunt**: 기존 M2 추적·공격 가지(TargetActor 사용).
       UpdateTarget 서비스가 CommandState/Marked 를 반영해 TargetActor 를 채움.
     - Observer Aborts 로 CommandState 변화 시 즉시 가지 전환.
  4. 명령 UI: `WBP_CommandBar` (현재 명령 상태·마크 대상 아이콘 표시, 쿨다운 없음).
- **[사람·PIE]** Q(공격)/E(집결)/R(마크) 눌러 **즉시** 반영되는지(딜레이 0 체감),
  락온 대상으로 3마리가 몰리는지 확인. 반응성이 이 게임의 생명.

## Feature 4 — 적이 가끔 트레이너를 노림 (긴장)

### [C++] M3-C5 · 적 타겟 선택에 트레이너 가중치
```
- Enemy AIController's target selection (its own UpdateTarget): with weight
  TrainerAggroWeight (or when no allied monster within R), pick the trainer as
  BB TargetActor instead of the nearest monster.
- UPROPERTY TrainerAggroWeight, TrainerAggroRadius. Exposes the "trainer priority"
  tension the design calls the hidden core.
```
- **[EDITOR]** 적 BP: Team=Hostile, 적용된 AIController 사용. 아레나에 적 몇 마리
  또는 간이 스포너 배치(정식 웨이브는 M5).
- **[사람·PIE]** 적이 이따금 몬스터를 무시하고 트레이너로 달려드는지 → 트레이너
  보호 긴장감 확인. `TrainerAggroWeight` 튜닝.

---

## M3 완료 체크리스트 (배리어 게이트)
- [ ] 컴파일 0 에러.
- [ ] [사람·PIE] 3마리 스폰·지휘(Q/E/R 즉발)·부활(8초) 동작.
- [ ] [사람·PIE] 트레이너 HP 0 → 전투 종료 + 패배 화면.
- [ ] [사람·PIE] 적이 가끔 트레이너를 노려 긴장 발생.
- [ ] 튜닝 변수(ReviveSeconds/PartySize/TrainerAggroWeight) BP Details 노출.

## Codex 주문 순서(M3)
C1(Health/패배) → C2(파티/부활) → C3(명령/마킹) → C4(BT/BB 확장) → C5(적 트레이너
어그로). C4 는 M2 BT 위에 얹으므로 M2 완료가 선행. 각 주문에 codex-on-Windows
쓰기버그 대응 클로즈 포함.

## 컷리스트 접점 (M3가 밀릴 때)
마킹(→명령 2개만) → 부활 정교화(→8초 고정) → 적 트레이너 어그로(→항상 최근접)
순으로 축소. 최후 방어선: 명령1개 + 몬스터1종 + 트레이너 패배조건 = 수직 슬라이스.
