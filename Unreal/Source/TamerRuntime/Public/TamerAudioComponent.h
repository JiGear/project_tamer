#pragma once

#include "Components/ActorComponent.h"
#include "TamerAudioComponent.generated.h"

class ACharacter;
class USoundBase;
class UTamerAudioProfile;
struct FHitResult;

UENUM(BlueprintType)
enum class ETamerAudioEvent : uint8
{
    Footstep,
    Land,
    Command,
    BasicAttack,
    Skill1,
    Skill2,
    Hit,
    DownDeath,
    Revive,
    UIConfirm,
    WaveTransition,
    RouteTransition
};

UCLASS(ClassGroup=(Tamer), BlueprintType, Blueprintable, meta=(BlueprintSpawnableComponent))
class TAMERRUNTIME_API UTamerAudioComponent final : public UActorComponent
{
    GENERATED_BODY()

public:
    UTamerAudioComponent();

    UFUNCTION(BlueprintCallable, Category="Tamer|Audio")
    bool SetAudioProfile(UTamerAudioProfile* InProfile);

    UFUNCTION(BlueprintPure, Category="Tamer|Audio")
    UTamerAudioProfile* GetAudioProfile() const { return AudioProfile; }

    UFUNCTION(BlueprintCallable, Category="Tamer|Audio")
    bool PlayAudioEvent(ETamerAudioEvent AudioEvent);

    UFUNCTION(BlueprintCallable, Category="Tamer|Audio") bool PlayFootstep();
    UFUNCTION(BlueprintCallable, Category="Tamer|Audio") bool PlayLand();
    UFUNCTION(BlueprintCallable, Category="Tamer|Audio") bool PlayCommand();
    UFUNCTION(BlueprintCallable, Category="Tamer|Audio") bool PlayBasicAttack();
    UFUNCTION(BlueprintCallable, Category="Tamer|Audio") bool PlaySkill1();
    UFUNCTION(BlueprintCallable, Category="Tamer|Audio") bool PlaySkill2();
    UFUNCTION(BlueprintCallable, Category="Tamer|Audio") bool PlayHit();
    UFUNCTION(BlueprintCallable, Category="Tamer|Audio") bool PlayDownDeath();
    UFUNCTION(BlueprintCallable, Category="Tamer|Audio") bool PlayRevive();
    UFUNCTION(BlueprintCallable, Category="Tamer|Audio") bool PlayUIConfirm();
    UFUNCTION(BlueprintCallable, Category="Tamer|Audio") bool PlayWaveTransition();
    UFUNCTION(BlueprintCallable, Category="Tamer|Audio") bool PlayRouteTransition();

    virtual void BeginPlay() override;

private:
    UPROPERTY(EditAnywhere, Category="Tamer|Audio", meta=(AllowPrivateAccess="true"))
    TObjectPtr<UTamerAudioProfile> AudioProfile;

    float AccumulatedFootstepDistance = 0.0f;
    float LastFootstepTime = -BIG_NUMBER;

    void BindMovementEvents();
    void ResetFootstepCadence();
    USoundBase* ResolveSound(ETamerAudioEvent AudioEvent) const;
    UFUNCTION()
    void HandleMovementUpdated(float DeltaSeconds, FVector OldLocation, FVector OldVelocity);
    UFUNCTION()
    void HandleLanded(const FHitResult& Hit);
};
