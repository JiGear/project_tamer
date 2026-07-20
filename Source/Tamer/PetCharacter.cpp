// Copyright (c) project_tamer. 학습용 프로토타입.

#include "PetCharacter.h"
#include "MonsterCharacter.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"

APetCharacter::APetCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
}

void APetCharacter::InitAsType(EPetType InType)
{
	PetType = InType;
	ApplyStats(PetDefaults::Get(InType));
}

bool APetCharacter::IsHostileTo(const ABaseCreature* Other) const
{
	// 펫은 몬스터에게 적대적
	return Other && Other->IsA(AMonsterCharacter::StaticClass());
}

AMonsterCharacter* APetCharacter::FindNearestMonster() const
{
	AMonsterCharacter* Best = nullptr;
	float BestDistSq = FMath::Square(Stats.AggroRange);
	const FVector MyLoc = GetActorLocation();

	for (TActorIterator<AMonsterCharacter> It(GetWorld()); It; ++It)
	{
		AMonsterCharacter* Monster = *It;
		if (!Monster || Monster->IsDead())
		{
			continue;
		}
		const float DistSq = FVector::DistSquared2D(MyLoc, Monster->GetActorLocation());
		if (DistSq <= BestDistSq)
		{
			BestDistSq = DistSq;
			Best = Monster;
		}
	}
	return Best;
}

void APetCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (IsDead())
	{
		return;
	}

	// 주인이 지정 안 됐으면 플레이어 폰을 자동으로 잡음
	if (!OwnerToFollow)
	{
		OwnerToFollow = UGameplayStatics::GetPlayerPawn(this, 0);
	}

	// 1) 근처 몬스터가 있으면 전투 우선
	if (AMonsterCharacter* Monster = FindNearestMonster())
	{
		const float Dist = MoveTowards(Monster, DeltaSeconds);
		if (Dist <= Stats.AttackRange)
		{
			TryAttack(Monster, DeltaSeconds);
		}
		return;
	}

	// 2) 몬스터가 없으면 주인 따라가기 (일정 거리 유지)
	if (OwnerToFollow)
	{
		const float DistToOwner = FVector::Dist2D(GetActorLocation(), OwnerToFollow->GetActorLocation());
		if (DistToOwner > FollowDistance)
		{
			MoveTowards(OwnerToFollow, DeltaSeconds);
		}
	}
}
