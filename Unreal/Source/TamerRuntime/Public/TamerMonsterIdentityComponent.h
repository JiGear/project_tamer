#pragma once

#include "Components/ActorComponent.h"
#include "TamerRunTypes.h"
#include "TamerMonsterIdentityComponent.generated.h"

UCLASS(ClassGroup=(Tamer), BlueprintType, meta=(BlueprintSpawnableComponent))
class TAMERRUNTIME_API UTamerMonsterIdentityComponent final : public UActorComponent
{
    GENERATED_BODY()

public:
    UTamerMonsterIdentityComponent();

    UFUNCTION(BlueprintPure, Category="Tamer|Monster")
    FName GetMonsterId() const { return Identity.MonsterId; }

    UFUNCTION(BlueprintPure, Category="Tamer|Monster")
    FTamerPrototypeMonster GetIdentity() const { return Identity; }

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleInstanceOnly, Category="Tamer|Monster")
    FTamerPrototypeMonster Identity;
};
