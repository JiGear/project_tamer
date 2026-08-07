#include "TamerAnimationBootstrapSubsystem.h"

#include "GameFramework/Actor.h"
#include "TamerAnimationDriverComponent.h"
#include "TamerAnimationProfile.h"

UTamerAnimationDriverComponent* UTamerAnimationBootstrapSubsystem::EnsureAnimationDriver(
    AActor* OwnerActor,
    UTamerAnimationProfile* AnimationProfile)
{
    if (!IsValid(OwnerActor) || OwnerActor->GetWorld() != GetWorld())
    {
        return nullptr;
    }

    if (UTamerAnimationDriverComponent* Existing = OwnerActor->FindComponentByClass<UTamerAnimationDriverComponent>())
    {
        if (AnimationProfile)
        {
            Existing->SetAnimationProfile(AnimationProfile);
        }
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
    if (AnimationProfile)
    {
        Driver->SetAnimationProfile(AnimationProfile);
    }
    Driver->RegisterComponent();
    return Driver;
}
