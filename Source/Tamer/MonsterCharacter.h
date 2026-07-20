// Copyright (c) project_tamer. 학습용 프로토타입.

#pragma once

#include "CoreMinimal.h"
#include "BaseCreature.h"
#include "MonsterCharacter.generated.h"

/**
 * 몬스터 (1종).
 *  - AggroRange 안의 가장 가까운 펫/플레이어를 쫓아가 근접 공격
 *  - 대상이 없으면 제자리 대기
 */
UCLASS()
class TAMER_API AMonsterCharacter : public ABaseCreature
{
	GENERATED_BODY()

public:
	AMonsterCharacter();

	virtual void Tick(float DeltaSeconds) override;

	virtual bool IsHostileTo(const ABaseCreature* Other) const override;

protected:
	virtual void BeginPlay() override;

	// 가장 가까운 공격 대상(펫) 탐색
	ABaseCreature* FindNearestTarget() const;
};
