#include "TamerMonsterIdentityComponent.h"

#include "Engine/GameInstance.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TamerRunSubsystem.h"

namespace
{
float RoleScale(ETamerMonsterFunction Function)
{
    switch (Function)
    {
    case ETamerMonsterFunction::Vanguard: return 1.14f;
    case ETamerMonsterFunction::Ranger: return 0.92f;
    case ETamerMonsterFunction::Debuffer: return 1.04f;
    case ETamerMonsterFunction::Mender: return 1.08f;
    case ETamerMonsterFunction::Striker:
    default: return 1.0f;
    }
}
}

UTamerMonsterIdentityComponent::UTamerMonsterIdentityComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UTamerMonsterIdentityComponent::BeginPlay()
{
    Super::BeginPlay();
    AActor* OwnerActor = GetOwner();
    UGameInstance* GameInstance = GetWorld() ? GetWorld()->GetGameInstance() : nullptr;
    UTamerRunSubsystem* Run = GameInstance ? GameInstance->GetSubsystem<UTamerRunSubsystem>() : nullptr;
    if (!OwnerActor || !Run)
    {
        return;
    }

    const FName MonsterId = Run->ClaimNextEncounterMonsterId();
    if (MonsterId.IsNone() || !Run->GetMonster(MonsterId, Identity))
    {
        return;
    }

    OwnerActor->Tags.AddUnique(TEXT("TamerEnemy"));
    OwnerActor->Tags.AddUnique(Identity.MonsterId);
    OwnerActor->SetActorScale3D(OwnerActor->GetActorScale3D() * RoleScale(Identity.Function));
    if (ACharacter* Character = Cast<ACharacter>(OwnerActor))
    {
        if (UCharacterMovementComponent* Movement = Character->GetCharacterMovement())
        {
            Movement->MaxWalkSpeed = Identity.MoveSpeed;
        }
    }

    UE_LOG(LogTemp, Display,
        TEXT("[TamerRun][MonsterAssigned] Actor=%s Id=%s HP=%d Attack=%d Range=%.0f Speed=%.0f"),
        *OwnerActor->GetName(),
        *Identity.MonsterId.ToString(),
        Identity.BaseHP,
        Identity.BaseAttack,
        Identity.AttackRange,
        Identity.MoveSpeed);
}
