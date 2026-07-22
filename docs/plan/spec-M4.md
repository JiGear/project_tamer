# Spec — M4 적 2종 + 보스 + 펫 3종 구분 + 스테이지 조립 (DRAFT / 검토용)

> 형식: **[C++] Codex 주문서(영어)** + **[EDITOR] 사람 작업(한글 설명서)** +
> **[사람·PIE]** 감각/검증. 이 마일스톤이 **"한 스테이지 완성(수직 슬라이스)"**.
>
> ⚠️ 규모가 큽니다 — 필요 시 **M4a(적+보스)** / **M4b(펫 구분+스테이지 조립)**
> 로 쪼개 병렬 dispatch 가능. 아래는 한 문서로 두되 sub-feature 단위로 주문.

**DoD**: 근접·원거리 적과 보스가 있는 아레나에서, 트레이너+펫3마리로 웨이브를
버티고 **보스까지 처치하면 승리**, 트레이너 사망 시 패배. 컴파일 0 에러.

> 재사용 원칙: 적·펫·보스 모두 M2의 `AMonsterCharacter` + BT 기반. **Team ID**
> 만 다르고(펫=Allied, 적/보스=Hostile) AI 골격을 공유한다.

---

## Feature 1 — 근접 적 (Melee Enemy)

### [C++] M4-C1 · 근접 적 = 기존 몬스터 AI 재사용
```
- No new class ideally: BP_Enemy_Melee derives from AMonsterCharacter, Team=Hostile.
- Enemy AIController = reuse AMonsterAIController; its UpdateTarget for Hostile
  team perceives pets + trainer, applies M3-C5 TrainerAggroWeight (sometimes
  picks the trainer). Confirm GetTeamAttitude makes Allied a valid enemy target.
- If enemy needs different stats, feed a UMonsterStatData (see Feature 4).
```
### [EDITOR] M4-H1 · 근접 적 BP
- **무엇**: `AMonsterCharacter` 상속 `BP_Enemy_Melee`, Paragon 미니언(적 색조).
- **방법**: BP_Monster 절차 반복 → **Team=Hostile**, AIController=`BP_MonsterAIController`,
  BT/BB = 기존(또는 `BT_Enemy` 사본). 근접 공격 몽타주 지정.
- **[사람·PIE]** 적이 펫/트레이너를 추적·공격하는지, 가끔 트레이너로 향하는지 확인.

## Feature 2 — 원거리 적 (Ranged Enemy) — 강의 §7

### [C++] M4-C2 · Projectile + 원거리 공격 태스크
```
- AProjectile : AActor (UProjectileMovementComponent, USphereComponent).
  OnHit/OnOverlap: if target has UHealthComponent & is hostile-to-instigator →
  ApplyDamage(Damage); spawn impact VFX; destroy. UPROPERTY Speed, Damage,
  ImpactVFX, TSubclass. 
- UBTTask_RangedAttack : UBTTask_BlackboardBase : if in range & LOS → face target,
  play fire montage, on notify spawn AProjectile from muzzle socket toward
  TargetActor; return result.
- UBTTask_FindShootPosition (simple): pick a point at PreferredRange from target
  (ring sample or reuse EQS later) → BB MoveGoal; ranged BT keeps distance.
- Ranged enemy uses AMonsterCharacter + a ranged BT (Feature via editor).
```
### [EDITOR] M4-H2 · 원거리 적 BP + 투사체 + 원거리 BT
- **무엇**: `BP_Enemy_Ranged`(Paragon 원거리 히어로), `BP_Projectile`, `BT_Enemy_Ranged`.
- **방법**:
  1. `BP_Projectile`(AProjectile 상속): Sphere 콜리전 + 메시/Niagara 트레일(임시),
     Speed·Damage 지정.
  2. 원거리 적 메시에 **muzzle 소켓** 추가(스켈레톤 에디터 → Add Socket, 손/무기 끝).
  3. `BT_Enemy_Ranged`: 최상위 Selector — [타겟 있음] → **거리 유지**(FindShootPosition
     →MoveTo) → **RangedAttack**(사거리·시야 조건 Decorator). observer aborts.
  4. 발사 몽타주 `AM_Ranged_Fire` 에 발사 타이밍 노티파이(투사체 스폰) 배치.
- **[사람·PIE]** 원거리 적이 거리를 두고 투사체를 쏘는지, 펫이 접근하면 물러나는지.

## Feature 3 — 보스 (Giant) — 강의 §8

### [C++] M4-C3 · 보스 페이즈 + 패턴 + 트레이너 우선
```
- ABossCharacter : AMonsterCharacter (Team=Hostile). Higher MaxHealth.
- Phase logic: bind HealthComponent OnHealthChanged; when Health% crosses
  PhaseThresholds (e.g. 0.5) → advance Phase; broadcast OnPhaseChanged (unlock
  new BT branch via BB key BossPhase:int).
- 2+ melee abilities (combo): montages with hand/weapon collision hit windows
  (reuse M1 trace). One heavy "slam".
- "Trainer-priority" pattern: a BT branch that periodically forces TargetActor=
  trainer regardless of aggro (design's tension). Gate by BossPhase or a timer.
- (Optional / cut-list) Summon adds ability: spawn N BP_Enemy_Melee.
- UPROPERTY: PhaseThresholds, TrainerHuntInterval, montages, SummonCount.
```
### [EDITOR] M4-H3 · 보스 BP + BT + 보스바
- **무엇**: `BP_Boss`(대형 Paragon 히어로), `BT_Boss`, 보스 체력바 위젯.
- **방법**:
  1. `BP_Boss`(ABossCharacter): 큰 메시, MaxHealth 높게, 손/무기 **콜리전 박스**
     추가(공격 판정).
  2. `BT_Boss`: Selector 상위에 `BossPhase` Decorator 분기 —
     Phase1(기본 근접 콤보) / Phase2(추가 패턴 + 트레이너 우선 브랜치).
     콤보는 Sequence[근접A → 근접B], observer aborts.
  3. **보스바 위젯** `WBP_BossBar`(화면 상단): 보스 등장 시 표시, 사망 시 제거
     (강의 §8 "Boss bar draw/remove").
- **[사람·PIE]** 보스가 페이즈 전환(체력 50%)하고, 이따금 트레이너를 직접 노리는지.

## Feature 4 — 펫 3종 구분 (가벼운 차별화)

### [C++] M4-C4 · Stat DataAsset 로 펫/유닛 파라미터화
```
- UMonsterStatData : UDataAsset { MaxHealth, MoveSpeed, AttackRange, AttackPower,
  bIsRanged, SkeletalMesh soft-ref (optional), AttackMontage soft-ref }.
- AMonsterCharacter reads a UMonsterStatData* StatData on BeginPlay to init
  health/speed/range. One class, data-driven variants — no per-pet subclass.
- 3 pet archetypes via 3 data assets: e.g. Tank(느림·고체력·근접),
  Striker(빠름·근접 딜), Ranger(원거리, bIsRanged + projectile like M4-C2).
```
### [EDITOR] M4-H4 · 펫 3종 DataAsset + BP
- **방법**: `DA_Pet_Tank`/`DA_Pet_Striker`/`DA_Pet_Ranger` 3개 생성(값·메시 지정).
  `BP_Pet_*` 3개(또는 BP 1개 + 스폰 시 DataAsset 주입). PartyComponent(M3)가
  3종을 각 1마리씩 스폰하도록 MonsterClass/StatData 배열로 변경.
- **[사람·PIE]** 3펫이 시각·스탯·역할(탱/딜/원거리)로 구분되는지.

## Feature 5 — 스테이지 조립 (웨이브 → 보스) — 강의 §10

### [C++] M4-C5 · WaveManager / GameMode 스테이지 흐름
```
- Wave definition: DataTable row { EnemyClass, Count, SpawnDelay } (FTableRowBase).
- ATamerGameMode (or UWaveManager component): start wave → spawn its enemies at
  spawn points → track alive count → when 0, next wave. Final wave = boss.
- On boss death → EndRun(bWin=true) (victory). On trainer death → EndRun(false).
- Broadcast OnWaveChanged / OnEnemyCountChanged for UI.
- UPROPERTY: WaveTable, TArray<spawn point tags>, bBossOnFinalWave.
```
### [EDITOR] M4-H5 · 웨이브 데이터 + 스폰 포인트 + UI + 승리화면
- **방법**:
  1. **DataTable** `DT_Waves`(Row Struct = 위 구조): Wave1 근접 3, Wave2 근접2+원거리1,
     Wave3 = 보스.
  2. 아레나에 **TargetPoint** 여러 개 배치(스폰 위치), 태그 지정.
  3. **웨이브 카운터 위젯** `WBP_WaveInfo`(현재 웨이브/남은 적) — 강의 §10.
  4. **승리 화면** `WBP_Victory` + GameMode EndRun(win) 연결.
- **[사람·PIE]** Wave1→2→보스→승리, 트레이너 사망→패배 전체 흐름 완주.

---

## M4 완료 체크리스트 (스테이지 슬라이스 게이트)
- [ ] 컴파일 0 에러.
- [ ] [사람·PIE] 근접·원거리 적이 각자 AI로 동작.
- [ ] [사람·PIE] 보스 페이즈 전환 + 트레이너 우선 패턴.
- [ ] [사람·PIE] 펫 3종이 역할로 구분됨.
- [ ] [사람·PIE] 웨이브→보스→승리 / 트레이너 사망→패배 흐름 완주.

## Codex 주문 순서(M4)
C1(근접적, 거의 재사용) → C4(StatData 파라미터화) → C2(투사체/원거리) →
C3(보스) → C5(웨이브/흐름). C4를 먼저 하면 적·펫·보스가 데이터 주도로 깔끔.
분할 시 M4a=C1~C3(전투 유닛), M4b=C4~C5(구분+조립). codex-on-Windows 쓰기버그
대응 클로즈 포함.
