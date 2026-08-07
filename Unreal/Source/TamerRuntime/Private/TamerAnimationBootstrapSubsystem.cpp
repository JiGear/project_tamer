#include "TamerAnimationBootstrapSubsystem.h"

#include "GameFramework/Actor.h"
#include "TamerAnimationDriverComponent.h"

UTamerAnimationDriverComponent* UTamerAnimationBootstrapSubsystem::EnsureAnimationDriver(AActor* OwnerActor)
{
    if (!IsValid(OwnerActor) || OwnerActor->GetWorld() != GetWorld())
    {
        return nullptr;
    }

    if (UTamerAnimationDriverComponent* Existing = OwnerActor->FindComponentByClass<UTamerAnimationDriverComponent>())
    {
        return Existing;
    }

    UTamerAnimationDriverComponent* Driver = NewObject<UTamerAnimationDriverComponent>(
        OwnerActor,
        UTamerAnimationDriverComponent::StaticClass(),
        TEXT("TamerAnimationDriver"));
    if (!Driver)
    {
        return nullptr;
    }

    OwnerActor->AddInstanceComponent(Driver);
    Driver->RegisterComponent();
    return Driver;
}
