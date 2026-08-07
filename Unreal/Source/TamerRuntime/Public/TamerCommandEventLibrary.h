#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"
#include "TamerCommandTypes.h"
#include "TamerCommandEventLibrary.generated.h"

class AActor;

UCLASS()
class TAMERRUNTIME_API UTamerCommandEventLibrary final : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintPure, Category="Tamer|Command", meta=(AutoCreateRefTerm="Recipients"))
    static FTamerCommandEvent MakeAttackCommandEvent(
        const TArray<AActor*>& Recipients,
        ETamerRecipientScope RecipientScope,
        AActor* CommandTargetActor);

    UFUNCTION(BlueprintPure, Category="Tamer|Command", meta=(AutoCreateRefTerm="PartyMembers"))
    static FTamerCommandEvent MakeAttackCommandEventForSelection(
        const TArray<AActor*>& PartyMembers,
        int32 SelectedPartyIndex,
        AActor* CommandTargetActor);

    UFUNCTION(BlueprintPure, Category="Tamer|Command")
    static bool IsSelectedCommandRecipient(
        int32 SelectedPartyIndex,
        int32 CandidatePartyIndex);

    UFUNCTION(BlueprintPure, Category="Tamer|Command", meta=(AutoCreateRefTerm="Recipients"))
    static FTamerCommandEvent MakeFollowCommandEvent(
        const TArray<AActor*>& Recipients,
        ETamerRecipientScope RecipientScope,
        AActor* TrainerActor);

    UFUNCTION(BlueprintPure, Category="Tamer|Command")
    static bool IsCommandEventWellFormed(
        const FTamerCommandEvent& CommandEvent,
        FText& FailureReason);
};
