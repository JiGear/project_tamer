#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "TamerRunTypes.h"
#include "TamerRunBlueprintLibrary.generated.h"

UCLASS()
class TAMERRUNTIME_API UTamerRunBlueprintLibrary final : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category="Tamer|Run", meta=(WorldContext="WorldContextObject"))
    static FTamerRunResolution CompletePrototypeEncounter(
        const UObject* WorldContextObject,
        bool bVictory = true);
};
