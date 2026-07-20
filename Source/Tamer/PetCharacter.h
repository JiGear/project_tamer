// Copyright (c) project_tamer. 학습용 프로토타입.

#pragma once

#include "CoreMinimal.h"
#include "BaseCreature.h"
#include "PetCharacter.generated.h"

class AMonsterCharacter;

/**
 * 테이밍 펫.
 *  - 평소: 플레이어(주인)를 일정 거리 유지하며 따라다님
 *  - 근처에 몬스터가 있으면: 몬스터에게 달려가 근접 공격
 *
 * 지금은 AI 로직을 Tick(C++)으로 구현. 다음 단계에서 이 판단 구조를
 * Behavior Tree + Blackboard 로 옮기면 그대로 학습용 BT 예제가 됨.
 */
UCLASS()
class TAMER_API APetCharacter : public ABaseCreature
{
	GENERATED_BODY()

public:
	APetCharacter();

	virtual void Tick(float DeltaSeconds) override;

	virtual bool IsHostileTo(const ABaseCreature* Other) const override;

	// 스폰 시 종류 지정 → 해당 종류의 기본 능력치 적용
	UFUNCTION(BlueprintCallable, Category = "Tamer")
	void InitAsType(EPetType InType);

	// 따라다닐 주인(보통 플레이어 폰)
	UPROPERTY(BlueprintReadWrite, Category = "Tamer")
	TObjectPtr<AActor> OwnerToFollow;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tamer")
	EPetType PetType = EPetType::Guardian;

protected:
	// 주인과 이 거리보다 멀어지면 따라감
	UPROPERTY(EditAnywhere, Category = "Tamer")
	float FollowDistance = 300.f;

	// 가장 가까운 적 몬스터 탐색 (AggroRange 안)
	AMonsterCharacter* FindNearestMonster() const;
};
