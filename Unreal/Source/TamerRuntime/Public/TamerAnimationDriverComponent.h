#pragma once

#include "Components/ActorComponent.h"
#include "TimerManager.h"
#include "TamerAnimationDriverComponent.generated.h"

class UAnimSequenceBase;
class ACharacter;
class USkeletalMeshComponent;
class UTamerAnimationProfile;
struct FHitResult;
enum EMovementMode;

UCLASS(ClassGroup=(Tamer), BlueprintType, Blueprintable, meta=(BlueprintSpawnableComponent))
class TAMERRUNTIME_API UTamerAnimationDriverComponent final : public UActorComponent
{
    GENERATED_BODY()

public:
    UTamerAnimationDriverComponent();

    UFUNCTION(BlueprintCallable, Category="Tamer|Animation")
    bool SetAnimationProfile(UTamerAnimationProfile* InProfile);

    UFUNCTION(BlueprintPure, Category="Tamer|Animation")
    UTamerAnimationProfile* GetAnimationProfile() const { return AnimationProfile; }

    UFUNCTION(BlueprintCallable, Category="Tamer|Animation")
    bool PlayCommand();

    UFUNCTION(BlueprintCallable, Category="Tamer|Animation")
    bool PlaySkill1();

    UFUNCTION(BlueprintCallable, Category="Tamer|Animation")
    bool PlaySkill2();

    UFUNCTION(BlueprintCallable, Category="Tamer|Animation")
    bool PlayHit();

    UFUNCTION(BlueprintCallable, Category="Tamer|Animation")
    bool PlayDeath();

    UFUNCTION(BlueprintPure, Category="Tamer|Animation")
    bool IsDefeated() const { return bDefeated; }

    virtual void BeginPlay() override;

private:
    UPROPERTY(EditAnywhere, Category="Tamer|Animation", meta=(AllowPrivateAccess="true"))
    TObjectPtr<UTamerAnimationProfile> AnimationProfile;

    UPROPERTY(Transient)
    TObjectPtr<USkeletalMeshComponent> DrivenMesh;

    UPROPERTY(Transient)
    TObjectPtr<UAnimSequenceBase> CommandAnimation;

    UPROPERTY(Transient)
    TObjectPtr<UAnimSequenceBase> IdleAnimation;

    UPROPERTY(Transient)
    TObjectPtr<UAnimSequenceBase> MoveAnimation;

    UPROPERTY(Transient)
    TObjectPtr<UAnimSequenceBase> JumpAnimation;

    UPROPERTY(Transient)
    TObjectPtr<UAnimSequenceBase> Skill1Animation;

    UPROPERTY(Transient)
    TObjectPtr<UAnimSequenceBase> Skill2Animation;

    UPROPERTY(Transient)
    TObjectPtr<UAnimSequenceBase> HitAnimation;

    UPROPERTY(Transient)
    TObjectPtr<UAnimSequenceBase> DeathAnimation;

    bool bDefeated = false;
    bool bPlayingMove = false;
    bool bAirborne = false;

    FTimerHandle OneShotTimerHandle;

    bool ResolveDrivenMesh();
    void LoadAnimations();
    void BindMovementUpdated();
    void BindMovementEvents();
    void PlayLocomotion(bool bShouldMove);
    void PlayJump();
    void ResumeLocomotion();
    UFUNCTION()
    void HandleMovementUpdated(float DeltaSeconds, FVector OldLocation, FVector OldVelocity);
    UFUNCTION()
    void HandleMovementModeChanged(ACharacter* Character, EMovementMode PreviousMovementMode, uint8 PreviousCustomMode);
    UFUNCTION()
    void HandleLanded(const FHitResult& Hit);
    UFUNCTION()
    void HandleOneShotFinished();
    bool PlayOneShot(UAnimSequenceBase* Animation, bool bTerminal = false);
};
