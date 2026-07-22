# Spec — M2 몬스터 AI v1 (DRAFT / 검토용)

> 형식: **[C++] Codex 주문서(영어)** + **[EDITOR] 사람 작업(한글 설명서)**.
> 감각/에디터 검증은 **[사람·PIE]**. 엔진 UE5.4+.
>
> 핵심: 강의 §5 "적 AI"를 그대로 **아군 몬스터 AI**로 쓴다. **Generic Team ID**
> 로 아군/적을 가르고, **5노드 Behavior Tree** 로 추적→공격 루프를 만든다(학습목표).

**DoD**: Gameplay Debugger(`` ` `` 키)로 BT 노드 전이가 거리/타겟에 따라 바뀌는
것을 확인. 몬스터 1종이 적을 인지→추적→근접공격. 컴파일 0 에러.

---

## Feature 1 — 몬스터 폰 + 팀 소속

### [C++] M2-C1 · AMonsterCharacter
```
AMonsterCharacter : ACharacter, public ITargetable, public IGenericTeamAgentInterface
- ETamerTeam { Allied, Hostile, Neutral } (uint8). GetGenericTeamId() returns it;
  SetTeam(ETamerTeam). Used by perception to tell friend from foe.
- ITargetable::GetLockOnPoint() → head/chest socket world location.
- Reuse M1 combat hooks: AttackMontage, MeleeHitWindow notify, hit trace,
  ApplyKnockback/HitStop on hit (share the M1 combat code path; extract a
  UCombatComponent if convenient so trainer+monster+enemy share it).
- Simple health for now: expose ReceiveHit()/current HP via a placeholder
  UHealthComponent (M3 formalizes). Death → OnDeath delegate (M3 revive listens).
- UPROPERTY EditAnywhere: Team, AttackRange, montage/feel vars.
```

### [EDITOR] M2-H1 · BP_Monster (Paragon 미니언 장착)
- **무엇**: `AMonsterCharacter` 상속 BP `BP_Monster` + Paragon 크리처 메시.
- **왜**: 로직은 C++, 메시·애니는 에셋.
- **방법**:
  1. 콘텐츠 브라우저 우클릭 → Blueprint Class → `MonsterCharacter` 검색 →
     `BP_Monster` (`Content/Blueprints/Monsters/`).
  2. Mesh 슬롯에 Paragon Minion(또는 크리처 히어로) 스켈레탈 메시. Transform
     Z≈-90, Yaw -90 로 캡슐에 발 맞춤.
  3. Class Defaults → **Team = Allied**.
  4. Anim Class 는 M2-H4의 몬스터 AnimBP로.

## Feature 2 — AIController + 인지(Perception) + 팀

### [C++] M2-C2 · AMonsterAIController
```
AMonsterAIController : AAIController, public IGenericTeamAgentInterface
- Components: UAIPerceptionComponent + UAISenseConfig_Sight (radius, lose radius,
  peripheral angle, DetectionByAffiliation: Enemies=true, Friendlies/Neutrals=false).
- Team: mirror possessed pawn's team (SetGenericTeamId from AMonsterCharacter).
  Implement GetTeamAttitudeTowards so Allied vs Hostile => Hostile attitude
  (this makes perception report only enemies).
- OnPossess: init Blackboard from BlackboardData, RunBehaviorTree(BehaviorTree).
  UPROPERTY UBehaviorTree* BehaviorTree; UBlackboardData* BlackboardAsset (assign
  in BP defaults or via code).
- On perception updated: (handled by the UpdateTarget service instead — keep the
  controller thin.)
```

### [EDITOR] M2-H2 · AIController BP + 인지 튜닝
- **무엇**: `BP_MonsterAIController` 만들고 Sight 파라미터 조정, BT/BB 지정.
- **왜**: 시야 반경/각도는 에디터 값. BT/BB 에셋 포인터 연결.
- **방법**:
  1. `AMonsterAIController` 상속 BP `BP_MonsterAIController`.
  2. Details → AIPerception → Sight Config: **Sight Radius**(예 1500),
     **Lose Sight Radius**(1800), **Peripheral Vision Half Angle**(60),
     **Detect: Enemies 체크 / Friendlies·Neutrals 해제**.
  3. Class Defaults → `Behavior Tree` = `BT_Monster`, `Blackboard Asset` = `BB_Monster`.
  4. `BP_Monster` → Pawn → **AI Controller Class = BP_MonsterAIController**,
     **Auto Possess AI = Placed in World or Spawned**.

## Feature 3 — Blackboard + Behavior Tree (5노드 잡몹 트리)

### [C++] M2-C3 · Native BT tasks + service (학습 핵심)
```
- UBTService_UpdateTarget : UBTService (tick every ~0.3s):
    · read perceived hostiles from the controller's perception;
    · pick nearest (or, in M3, prefer marked/commanded target);
    · write BB TargetActor; write DistanceToTarget = dist(pawn, target).
- UBTTask_MeleeAttack : UBTTask_BlackboardBase :
    · if DistanceToTarget <= AttackRange: face target, play AttackMontage, run the
      M1 hit trace during MeleeHitWindow; return InProgress until montage ends,
      then Succeeded. Else Failed.
- Chase can use the built-in Move To task (no custom code) targeting BB TargetActor.
- Blackboard keys (define in asset, access by name in C++):
    TargetActor : Object(Actor)
    DistanceToTarget : Float
    (M3 adds: CommandState : Enum, CommandTarget : Object, MarkedActor : Object)
```

### [EDITOR] M2-H3 · BB_Monster + BT_Monster 조립 (설명서)
- **무엇**: Blackboard 에셋과 Behavior Tree 에셋을 만들고 노드를 배치.
- **왜**: BT/BB 는 바이너리(.uasset)라 Codex 불가 → 사람이 에디터에서. 이게 이번
  마일스톤의 학습 포인트.
- **방법**:
  1. **Blackboard**: 우클릭 → Artificial Intelligence → **Blackboard** `BB_Monster`.
     상단 **New Key** 로: `TargetActor`(Object, Base=Actor), `DistanceToTarget`(Float).
  2. **Behavior Tree**: 우클릭 → Artificial Intelligence → **Behavior Tree**
     `BT_Monster`. 열면 상단에 Blackboard `BB_Monster` 자동 연결(안 되면 상단
     Details에서 지정).
  3. 노드 배치(루트에서 아래로 드래그해 연결):
     - Root → **Selector**(우클릭 Add Composite → Selector).
     - Selector 아래 좌측: **Sequence**.
       · Sequence에 **Decorator** 추가(노드 우클릭 → Add Decorator → **Blackboard**),
         Key=`TargetActor`, **Is Set**, **Observer Aborts = Both**.
         → 왜: 타겟이 생기면 즉시 이 가지로, 사라지면 즉시 빠져나오게.
       · Sequence 자식1: **Move To**(Task), Blackboard Key=`TargetActor`,
         Acceptable Radius = AttackRange 근처(예 150).
       · Sequence 자식2: **BTTask_MeleeAttack**(C++ 태스크).
     - Selector 아래 우측(타겟 없을 때): **Wait**(Task, 1s) 또는 순찰.
  4. 루트 노드 우클릭 → **Add Service → BTService_UpdateTarget** (주기 0.3s).
  5. Save. `BP_MonsterAIController` 에 `BT_Monster`/`BB_Monster` 연결 확인.
- **[사람·PIE]** 아레나에 적(Hostile 팀 더미) 배치 → PIE →  `` ` `` 키로 Gameplay
  Debugger 열고 숫자패드로 **AI 카테고리** 선택 → 화면에 현재 BT 노드 하이라이트·
  Blackboard 값이 뜬다. 몬스터가 적을 향해 이동→사거리에서 공격으로 전이하는지
  눈으로 확인. (BT 에디터를 PIE 중 열면 실행 노드가 노랗게 표시됨.)

## Feature 4 — 몬스터 로코모션 / 공격 애니

### [EDITOR] M2-H4 · 몬스터 AnimBP + 공격 몽타주
- **무엇**: 몬스터용 BlendSpace 로코모션 AnimBP + 공격 Montage(M1 방식 동일).
- **방법**: M1-H4/H5 와 동일 절차를 Paragon 미니언 스켈레톤으로 반복.
  공격 몽타주 `AM_Monster_Attack` 에 `MeleeHitWindow` 노티파이스테이트 배치 →
  `BP_Monster` AttackMontage 에 지정.

---

## M2 완료 체크리스트
- [ ] 컴파일 0 에러.
- [ ] [사람·PIE] 몬스터가 적 인지→Move To→근접공격 루프 동작.
- [ ] [사람·PIE] Gameplay Debugger 로 BT 전이·BB 값 확인.
- [ ] 팀 판정: 아군 몬스터는 다른 아군을 적으로 인지하지 않음.

## Codex 주문 순서(M2)
C1(몬스터 폰) → C2(AIController) → C3(BT 태스크/서비스). 각 주문에 "apply_patch
실패 시 PowerShell here-string 작성" 클로즈 포함. BT/BB 조립·인지 튜닝은 사람.
