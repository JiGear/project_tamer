#pragma once

#include "Components/ActorComponent.h"
#include "TamerCommandTypes.h"
#include "TamerCommandArtComponent.generated.h"

class AActor;

UENUM(BlueprintType)
enum class ETamerWindRushAttemptResult : uint8
{
    Rejected,
    Triggered,
    Cooldown
};

USTRUCT(BlueprintType)
struct TAMERRUNTIME_API FTamerWindRushExecution
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Command Art")
    ETamerWindRushAttemptResult Result = ETamerWindRushAttemptResult::Rejected;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Command Art")
    TObjectPtr<AActor> TargetActor;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Command Art")
    FVector LaunchVelocity = FVector::ZeroVector;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Command Art")
    float BonusDamage = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Command Art")
    float VisualScale = 1.0f;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Command Art")
    float PulseDuration = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Command Art")
    float CooldownRemaining = 0.0f;
};

UCLASS(ClassGroup=(Tamer), BlueprintType, meta=(BlueprintSpawnableComponent))
class TAMERRUNTIME_API UTamerCommandArtComponent final : public UActorComponent
{
    GENERATED_BODY()

public:
    UTamerCommandArtComponent();

    UFUNCTION(BlueprintCallable, Category="Tamer|Command Art")
    void InitializeForPartySlot(int32 PartySlotIndex);

    UFUNCTION(BlueprintPure, Category="Tamer|Command Art")
    FName GetInstanceLabel() const { return InstanceLabel; }

    UFUNCTION(BlueprintPure, Category="Tamer|Command Art")
    TArray<ETamerCommandArt> GetOwnedCommandArts() const { return OwnedCommandArts; }

    UFUNCTION(BlueprintPure, Category="Tamer|Command Art")
    bool HasCommandArt(ETamerCommandArt CommandArt) const;

    UFUNCTION(BlueprintCallable, Category="Tamer|Command Art")
    FTamerWindRushExecution TryBeginWindRush(
        const FTamerCommandEvent& CommandEvent,
        bool bIsDown);

    UFUNCTION(BlueprintPure, Category="Tamer|Command Art")
    static bool WasWindRushTriggered(const FTamerWindRushExecution& Execution);

    UFUNCTION(BlueprintPure, Category="Tamer|Command Art")
    float GetWindRushCooldownRemaining() const;

    UFUNCTION(BlueprintCallable, Category="Tamer|Command Art")
    void ResetWindRushCooldown();

private:
    UPROPERTY(VisibleInstanceOnly, Category="Tamer|Command Art")
    FName InstanceLabel = NAME_None;

    UPROPERTY(VisibleInstanceOnly, Category="Tamer|Command Art")
    TArray<ETamerCommandArt> OwnedCommandArts;

    UPROPERTY(EditAnywhere, Category="Tamer|Command Art|Balance Temp", meta=(ClampMin="0.0"))
    float WindRushCooldownDuration = 5.0f;

    UPROPERTY(EditAnywhere, Category="Tamer|Command Art|Balance Temp", meta=(ClampMin="0.0"))
    float WindRushMaxRange = 1000.0f;

    UPROPERTY(EditAnywhere, Category="Tamer|Command Art|Balance Temp", meta=(ClampMin="0.0"))
    float WindRushHorizontalImpulse = 1200.0f;

    UPROPERTY(EditAnywhere, Category="Tamer|Command Art|Balance Temp", meta=(ClampMin="0.0"))
    float WindRushBonusDamage = 10.0f;

    UPROPERTY(EditAnywhere, Category="Tamer|Command Art|Balance Temp", meta=(ClampMin="1.0"))
    float WindRushVisualScale = 1.25f;

    UPROPERTY(EditAnywhere, Category="Tamer|Command Art|Balance Temp", meta=(ClampMin="0.0"))
    float WindRushPulseDuration = 0.25f;

    UPROPERTY(Transient)
    float WindRushCooldownEndTime = 0.0f;
};
