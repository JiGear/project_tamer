// Copyright (c) project_tamer. 학습용 프로토타입.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "PetTypes.generated.h"

/**
 * 펫 종류. 3마리 프로토타입용 3종.
 *  - Guardian : 탱커. 느리지만 체력 높음.
 *  - Hunter   : 추적형. 공격력 높고 어그로 범위 넓음.
 *  - Scout    : 정찰형. 빠르지만 약함.
 */
UENUM(BlueprintType)
enum class EPetType : uint8
{
	Guardian	UMETA(DisplayName = "Guardian(수호자)"),
	Hunter		UMETA(DisplayName = "Hunter(추격자)"),
	Scout		UMETA(DisplayName = "Scout(정찰자)")
};

/**
 * 펫/몬스터의 능력치 한 줄.
 * DataTable(CSV) 로 밸런싱하고 싶을 때 이 구조체를 Row Struct 로 지정하면 됨.
 * (지금은 코드 기본값으로도 동작하므로 DataTable 이 없어도 작동함)
 */
USTRUCT(BlueprintType)
struct FCreatureStats : public FTableRowBase
{
	GENERATED_BODY()

	// 최대 체력
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MaxHealth = 100.f;

	// 이동 속도 (cm/s)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MoveSpeed = 400.f;

	// 근접 공격 데미지
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float AttackDamage = 10.f;

	// 공격 간격 (초)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float AttackInterval = 1.0f;

	// 공격이 닿는 거리 (cm)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float AttackRange = 150.f;

	// 적을 인지하는 거리 (cm)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float AggroRange = 1500.f;

	// 시각 구분용 색상 (기본 머티리얼 틴트)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	FLinearColor BodyColor = FLinearColor::White;
};

/** 펫 종류별 기본 능력치 반환 (DataTable 없이도 동작하도록 하는 코드 기본값) */
namespace PetDefaults
{
	inline FCreatureStats Get(EPetType Type)
	{
		FCreatureStats S;
		switch (Type)
		{
		case EPetType::Guardian:
			S.MaxHealth = 200.f;
			S.MoveSpeed = 300.f;
			S.AttackDamage = 8.f;
			S.AttackInterval = 1.2f;
			S.AggroRange = 1200.f;
			S.BodyColor = FLinearColor(0.15f, 0.4f, 1.0f); // 파랑
			break;
		case EPetType::Hunter:
			S.MaxHealth = 100.f;
			S.MoveSpeed = 450.f;
			S.AttackDamage = 18.f;
			S.AttackInterval = 0.9f;
			S.AggroRange = 1800.f;
			S.BodyColor = FLinearColor(1.0f, 0.25f, 0.15f); // 빨강
			break;
		case EPetType::Scout:
		default:
			S.MaxHealth = 70.f;
			S.MoveSpeed = 600.f;
			S.AttackDamage = 6.f;
			S.AttackInterval = 0.6f;
			S.AggroRange = 1500.f;
			S.BodyColor = FLinearColor(0.2f, 1.0f, 0.4f); // 초록
			break;
		}
		return S;
	}
}
