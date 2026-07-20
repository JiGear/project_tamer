// Copyright (c) project_tamer. 학습용 프로토타입.

#include "MonsterCharacter.h"
#include "PetCharacter.h"
#include "EngineUtils.h"

AMonsterCharacter::AMonsterCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AMonsterCharacter::BeginPlay()
{
	// 몬스터 기본 능력치 (펫보다 튼튼하고 공격력 있음)
	FCreatureStats MonsterStats;
	MonsterStats.MaxHealth = 150.f;
	MonsterStats.MoveSpeed = 350.f;
	MonsterStats.AttackDamage = 12.f;
	MonsterStats.AttackInterval = 1.5f;
	MonsterStats.AttackRange = 160.f;
	MonsterStats.AggroRange = 2000.f;
	MonsterStats.BodyColor = FLinearColor(0.5f, 0.1f, 0.6f); // 보라
	ApplyStats(MonsterStats);

	Super::BeginPlay();
}

bool AMonsterCharacter::IsHostileTo(const ABaseCreature* Other) const
{
	// 몬스터는 펫에게 적대적
	return Other && Other->IsA(APetCharacter::StaticClass());
}

ABaseCreature* AMonsterCharacter::FindNearestTarget() const
{
	ABaseCreature* Best = nullptr;
	float BestDistSq = FMath::Square(Stats.AggroRange);
	const FVector MyLoc = GetActorLocation();

	for (TActorIterator<APetCharacter> It(GetWorld()); It; ++It)
	{
		APetCharacter* Pet = *It;
		if (!Pet || Pet->IsDead())
		{
			continue;
		}
		const float DistSq = FVector::DistSquared2D(MyLoc, Pet->GetActorLocation());
		if (DistSq <= BestDistSq)
		{
			BestDistSq = DistSq;
			Best = Pet;
		}
	}
	return Best;
}

void AMonsterCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (IsDead())
	{
		return;
	}

	if (ABaseCreature* Target = FindNearestTarget())
	{
		const float Dist = MoveTowards(Target, DeltaSeconds);
		if (Dist <= Stats.AttackRange)
		{
			TryAttack(Target, DeltaSeconds);
		}
	}
}
