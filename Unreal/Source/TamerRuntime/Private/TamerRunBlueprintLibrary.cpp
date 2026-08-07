#include "TamerRunBlueprintLibrary.h"

#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "TamerRunSubsystem.h"

FTamerRunResolution UTamerRunBlueprintLibrary::CompletePrototypeEncounter(
    const UObject* WorldContextObject,
    bool bVictory)
{
    FTamerRunResolution Resolution;
    const UWorld* World = WorldContextObject ? WorldContextObject->GetWorld() : nullptr;
    UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
    UTamerRunSubsystem* Run = GameInstance ? GameInstance->GetSubsystem<UTamerRunSubsystem>() : nullptr;
    if (!Run)
    {
        Resolution.Summary = FText::FromString(TEXT("RunSubsystem을 찾을 수 없습니다."));
        return Resolution;
    }
    return Run->CompleteCurrentEncounter(bVictory);
}
