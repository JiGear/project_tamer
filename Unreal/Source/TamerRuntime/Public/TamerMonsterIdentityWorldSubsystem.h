#pragma once

#include "Subsystems/WorldSubsystem.h"
#include "TamerMonsterIdentityWorldSubsystem.generated.h"

UCLASS()
class TAMERRUNTIME_API UTamerMonsterIdentityWorldSubsystem final : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    virtual bool DoesSupportWorldType(EWorldType::Type WorldType) const override;
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;
    virtual void OnWorldBeginPlay(UWorld& InWorld) override;

private:
    void HandleActorSpawned(AActor* Actor);
    void AttachIdentityIfEnemy(AActor* Actor) const;

    FDelegateHandle ActorSpawnedHandle;
};
