// Copyright (c) project_tamer. 학습용 프로토타입.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PetTypes.h"
#include "TamerGameMode.generated.h"

class APetCharacter;
class AMonsterCharacter;

/**
 * 프로토타입 게임 모드.
 * BeginPlay 에서 플레이어 주변에 펫 3마리(Guardian/Hunter/Scout)와
 * 몬스터 1마리를 스폰해서 레벨에 배치한다.
 *
 * → 빈 레벨(바닥 + PlayerStart)만 있어도 "작동 확인" 이 되도록 설계.
 */
UCLASS()
class TAMER_API ATamerGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATamerGameMode();

protected:
	virtual void BeginPlay() override;

	// 스폰할 펫 종류 목록 (기본: 3종 1마리씩)
	UPROPERTY(EditDefaultsOnly, Category = "Tamer|Spawn")
	TArray<EPetType> PetsToSpawn;

	// 스폰할 몬스터 수
	UPROPERTY(EditDefaultsOnly, Category = "Tamer|Spawn")
	int32 MonsterCount = 1;

	// 펫이 플레이어에서 얼마나 떨어져 스폰되는지 (cm)
	UPROPERTY(EditDefaultsOnly, Category = "Tamer|Spawn")
	float PetSpawnRadius = 300.f;

	// 몬스터가 플레이어에서 얼마나 떨어져 스폰되는지 (cm)
	UPROPERTY(EditDefaultsOnly, Category = "Tamer|Spawn")
	float MonsterSpawnDistance = 1500.f;

	// 클래스 지정 (에디터에서 BP 로 교체 가능)
	UPROPERTY(EditDefaultsOnly, Category = "Tamer|Spawn")
	TSubclassOf<APetCharacter> PetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Tamer|Spawn")
	TSubclassOf<AMonsterCharacter> MonsterClass;

private:
	void SpawnCreatures();
	FVector GetPlayerLocation() const;
};
