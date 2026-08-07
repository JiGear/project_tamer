#pragma once

#include "Subsystems/WorldSubsystem.h"
#include "TamerAnimationBootstrapSubsystem.generated.h"

class AActor;
class UTamerAnimationDriverComponent;
class UTamerAnimationProfile;

UCLASS(BlueprintType)
class TAMERRUNTIME_API UTamerAnimationBootstrapSubsystem final : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Tamer|Animation")
    UTamerAnimationDriverComponent* EnsureAnimationDriver(
        AActor* OwnerActor,
        UTamerAnimationProfile* AnimationProfile = nullptr);
};
