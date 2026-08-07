#pragma once

#include "Subsystems/WorldSubsystem.h"
#include "TamerAnimationBootstrapSubsystem.generated.h"

class AActor;
class UTamerAnimationDriverComponent;

UCLASS(BlueprintType)
class TAMERRUNTIME_API UTamerAnimationBootstrapSubsystem final : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Tamer|Animation")
    UTamerAnimationDriverComponent* EnsureAnimationDriver(AActor* OwnerActor);
};
