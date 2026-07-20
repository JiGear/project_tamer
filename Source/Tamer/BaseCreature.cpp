// Copyright (c) project_tamer. 학습용 프로토타입.

#include "BaseCreature.h"
#include "AIController.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/DamageEvents.h"
#include "Kismet/KismetMathLibrary.h"

ABaseCreature::ABaseCreature()
{
	PrimaryActorTick.bCanEverTick = true;

	// 캡슐 크기 (사람보다 살짝 작게)
	GetCapsuleComponent()->InitCapsuleSize(42.f, 88.f);

	// 눈에 보이는 몸통: 엔진 기본 실린더 메시. (에셋 임포트 없이 항상 존재)
	BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BodyMesh"));
	BodyMesh->SetupAttachment(GetCapsuleComponent());
	BodyMesh->SetRelativeLocation(FVector(0.f, 0.f, -88.f));
	BodyMesh->SetRelativeScale3D(FVector(0.8f, 0.8f, 1.76f));
	BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(
		TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		BodyMesh->SetStaticMesh(CylinderMesh.Object);
	}

	// AI 가 스폰/배치되면 자동으로 빙의하도록
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = AAIController::StaticClass();

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	bUseControllerRotationYaw = false;
}

void ABaseCreature::BeginPlay()
{
	Super::BeginPlay();

	// 현재 Stats 를 컴포넌트(이동속도/색상/체력)에 반영.
	// 펫은 스폰 직후 InitAsType() 이 다시 호출돼 종류별 값으로 덮어씀.
	ApplyStats(Stats);
}

void ABaseCreature::ApplyStats(const FCreatureStats& InStats)
{
	Stats = InStats;
	CurrentHealth = Stats.MaxHealth;

	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->MaxWalkSpeed = Stats.MoveSpeed;
	}

	// 색상 틴트: 다이나믹 머티리얼로 BaseColor 조정 (구분용)
	if (BodyMesh && BodyMesh->GetMaterial(0))
	{
		if (UMaterialInstanceDynamic* Dyn = BodyMesh->CreateAndSetMaterialInstanceDynamic(0))
		{
			// 엔진 기본 머티리얼 파라미터 이름은 프로젝트마다 다를 수 있어 색상 파라미터가
			// 없어도 안전하게 무시됨. 색이 안 먹으면 커스텀 머티리얼로 교체하면 됨.
			Dyn->SetVectorParameterValue(TEXT("Color"), Stats.BodyColor);
			Dyn->SetVectorParameterValue(TEXT("BaseColor"), Stats.BodyColor);
		}
	}
}

void ABaseCreature::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (AttackCooldown > 0.f)
	{
		AttackCooldown -= DeltaSeconds;
	}
}

float ABaseCreature::MoveTowards(const AActor* Target, float DeltaSeconds)
{
	if (!Target)
	{
		return TNumericLimits<float>::Max();
	}

	const FVector MyLoc = GetActorLocation();
	const FVector TargetLoc = Target->GetActorLocation();
	FVector ToTarget = TargetLoc - MyLoc;
	ToTarget.Z = 0.f;
	const float Distance = ToTarget.Size();

	if (Distance > KINDA_SMALL_NUMBER)
	{
		AddMovementInput(ToTarget.GetSafeNormal(), 1.f);
	}
	return Distance;
}

bool ABaseCreature::TryAttack(ABaseCreature* Target, float DeltaSeconds)
{
	if (!Target || Target->IsDead() || AttackCooldown > 0.f)
	{
		return false;
	}

	const float Dist = FVector::Dist2D(GetActorLocation(), Target->GetActorLocation());
	if (Dist <= Stats.AttackRange)
	{
		FDamageEvent DmgEvent;
		Target->TakeDamage(Stats.AttackDamage, DmgEvent, GetController(), this);
		AttackCooldown = Stats.AttackInterval;
		return true;
	}
	return false;
}

float ABaseCreature::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
	AController* EventInstigator, AActor* DamageCauser)
{
	const float Applied = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	CurrentHealth = FMath::Max(0.f, CurrentHealth - DamageAmount);

	UE_LOG(LogTemp, Log, TEXT("[Tamer] %s 피격 (-%.0f) -> HP %.0f/%.0f"),
		*GetName(), DamageAmount, CurrentHealth, Stats.MaxHealth);

	if (IsDead())
	{
		OnDied();
	}
	return Applied;
}

void ABaseCreature::OnDied()
{
	UE_LOG(LogTemp, Warning, TEXT("[Tamer] %s 사망"), *GetName());
	SetActorEnableCollision(false);
	SetLifeSpan(0.5f);
}
