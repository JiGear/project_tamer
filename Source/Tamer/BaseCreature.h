// Copyright (c) project_tamer. 학습용 프로토타입.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PetTypes.h"
#include "BaseCreature.generated.h"

class UStaticMeshComponent;

/**
 * 펫과 몬스터가 공유하는 베이스.
 *  - 능력치(FCreatureStats) 적용
 *  - 체력/데미지 처리
 *  - 몸통 색상 표시 (엔진 기본 실린더 메시 + 다이나믹 머티리얼 틴트)
 *  - 목표를 향해 걸어가고, 사거리 안이면 주기적으로 공격하는 공통 로직
 *
 * 스켈레탈 메시/애니메이션 없이도 "작동 확인" 이 되도록 캡슐 위에 기본 도형을 붙여서 눈에 보이게 함.
 */
UCLASS()
class TAMER_API ABaseCreature : public ACharacter
{
	GENERATED_BODY()

public:
	ABaseCreature();

	virtual void Tick(float DeltaSeconds) override;

	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
		AController* EventInstigator, AActor* DamageCauser) override;

	// 능력치 적용 (스폰 직후 호출). 이동속도/색상 등을 실제 컴포넌트에 반영.
	UFUNCTION(BlueprintCallable, Category = "Tamer")
	void ApplyStats(const FCreatureStats& InStats);

	// 이 크리처가 다른 크리처를 적으로 여기는지. 파생 클래스에서 판정.
	virtual bool IsHostileTo(const ABaseCreature* Other) const { return false; }

	bool IsDead() const { return CurrentHealth <= 0.f; }

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tamer")
	FCreatureStats Stats;

protected:
	virtual void BeginPlay() override;

	// 눈에 보이는 몸통 (엔진 기본 실린더)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tamer")
	TObjectPtr<UStaticMeshComponent> BodyMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tamer")
	float CurrentHealth = 100.f;

	// 다음 공격까지 남은 시간
	float AttackCooldown = 0.f;

	// 대상 쪽으로 이동. 반환값: 대상과의 거리
	float MoveTowards(const AActor* Target, float DeltaSeconds);

	// 대상이 사거리 안이면 공격(쿨다운 소모). 공격했으면 true.
	bool TryAttack(ABaseCreature* Target, float DeltaSeconds);

	void OnDied();
};
