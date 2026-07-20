// Copyright (c) project_tamer. 학습용 프로토타입.

#include "TamerGameMode.h"
#include "PetCharacter.h"
#include "MonsterCharacter.h"
#include "GameFramework/DefaultPawn.h"
#include "Kismet/GameplayStatics.h"

ATamerGameMode::ATamerGameMode()
{
	// 플레이어는 기본 폰(자유 이동)으로 - 별도 캐릭터 에셋 없이 테스트 가능.
	// 삼인칭 템플릿을 붙일 땐 여기 DefaultPawnClass 를 BP_ThirdPersonCharacter 로 바꾸면 됨.
	DefaultPawnClass = ADefaultPawn::StaticClass();

	// C++ 기본 클래스 사용. 에디터에서 BP 로 파생시키면 자동 교체됨.
	PetClass = APetCharacter::StaticClass();
	MonsterClass = AMonsterCharacter::StaticClass();

	// 기본 편성: 3종 1마리씩
	PetsToSpawn = { EPetType::Guardian, EPetType::Hunter, EPetType::Scout };
}

FVector ATamerGameMode::GetPlayerLocation() const
{
	if (APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0))
	{
		return Player->GetActorLocation();
	}
	return FVector::ZeroVector;
}

void ATamerGameMode::BeginPlay()
{
	Super::BeginPlay();
	SpawnCreatures();
}

void ATamerGameMode::SpawnCreatures()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const FVector Center = GetPlayerLocation();
	APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	// --- 펫 3마리: 플레이어 주변에 원형으로 배치 ---
	const int32 PetNum = PetsToSpawn.Num();
	for (int32 i = 0; i < PetNum; ++i)
	{
		const float Angle = (2.f * PI * i) / FMath::Max(1, PetNum);
		const FVector Offset(FMath::Cos(Angle) * PetSpawnRadius,
							 FMath::Sin(Angle) * PetSpawnRadius,
							 100.f);
		const FTransform SpawnT(FRotator::ZeroRotator, Center + Offset);

		APetCharacter* Pet = World->SpawnActor<APetCharacter>(
			PetClass ? *PetClass : APetCharacter::StaticClass(), SpawnT, Params);
		if (Pet)
		{
			Pet->InitAsType(PetsToSpawn[i]);
			Pet->OwnerToFollow = Player;
			UE_LOG(LogTemp, Log, TEXT("[Tamer] 펫 스폰: %s"), *Pet->GetName());
		}
	}

	// --- 몬스터: 플레이어 앞쪽 멀리 배치 ---
	for (int32 i = 0; i < MonsterCount; ++i)
	{
		const float Angle = (2.f * PI * i) / FMath::Max(1, MonsterCount);
		const FVector Offset(FMath::Cos(Angle) * MonsterSpawnDistance,
							 FMath::Sin(Angle) * MonsterSpawnDistance,
							 100.f);
		const FTransform SpawnT(FRotator::ZeroRotator, Center + Offset);

		AMonsterCharacter* Monster = World->SpawnActor<AMonsterCharacter>(
			MonsterClass ? *MonsterClass : AMonsterCharacter::StaticClass(), SpawnT, Params);
		if (Monster)
		{
			UE_LOG(LogTemp, Log, TEXT("[Tamer] 몬스터 스폰: %s"), *Monster->GetName());
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("[Tamer] 배치 완료 - 펫 %d, 몬스터 %d"), PetNum, MonsterCount);
}
