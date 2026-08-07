#pragma once

#include "Components/ActorComponent.h"
#include "TamerAnimationDriverComponent.generated.h"

class UAnimSequenceBase;
class USkeletalMeshComponent;
class UTamerAnimationProfile;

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
    TObjectPtr<UAnimSequenceBase> Skill1Animation;

    UPROPERTY(Transient)
    TObjectPtr<UAnimSequenceBase> Skill2Animation;

    UPROPERTY(Transient)
    TObjectPtr<UAnimSequenceBase> HitAnimation;

    UPROPERTY(Transient)
    TObjectPtr<UAnimSequenceBase> DeathAnimation;

    bool bDefeated = false;

    bool ResolveDrivenMesh();
    void LoadAnimations();
    bool PlayOneShot(UAnimSequenceBase* Animation, bool bTerminal = false);
};
