#include "TamerAnimationDriverComponent.h"

#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimSequenceBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"
#include "TamerAnimationProfile.h"

DEFINE_LOG_CATEGORY_STATIC(LogTamerAnimationDriver, Log, All);

UTamerAnimationDriverComponent::UTamerAnimationDriverComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UTamerAnimationDriverComponent::BeginPlay()
{
    Super::BeginPlay();
    ResolveDrivenMesh();
    LoadAnimations();
}

bool UTamerAnimationDriverComponent::SetAnimationProfile(UTamerAnimationProfile* InProfile)
{
    AnimationProfile = InProfile;
    bDefeated = false;
    LoadAnimations();
    return AnimationProfile != nullptr;
}

bool UTamerAnimationDriverComponent::ResolveDrivenMesh()
{
    if (DrivenMesh)
    {
        return true;
    }

    if (const ACharacter* Character = Cast<ACharacter>(GetOwner()))
    {
        DrivenMesh = Character->GetMesh();
    }
    if (!DrivenMesh && GetOwner())
    {
        DrivenMesh = GetOwner()->FindComponentByClass<USkeletalMeshComponent>();
    }
    return DrivenMesh != nullptr;
}

void UTamerAnimationDriverComponent::LoadAnimations()
{
    CommandAnimation = AnimationProfile ? AnimationProfile->Command.LoadSynchronous() : nullptr;
    Skill1Animation = AnimationProfile ? AnimationProfile->Skill1.LoadSynchronous() : nullptr;
    Skill2Animation = AnimationProfile ? AnimationProfile->Skill2.LoadSynchronous() : nullptr;
    HitAnimation = AnimationProfile ? AnimationProfile->Hit.LoadSynchronous() : nullptr;
    DeathAnimation = AnimationProfile ? AnimationProfile->Death.LoadSynchronous() : nullptr;
}

bool UTamerAnimationDriverComponent::PlayOneShot(UAnimSequenceBase* Animation, bool bTerminal)
{
    if (bDefeated || !Animation || !ResolveDrivenMesh())
    {
        return false;
    }

    UAnimInstance* AnimInstance = DrivenMesh->GetAnimInstance();
    if (!AnimInstance || !AnimationProfile)
    {
        return false;
    }

    UAnimMontage* DynamicMontage = AnimInstance->PlaySlotAnimationAsDynamicMontage(
        Animation,
        AnimationProfile->SlotName,
        AnimationProfile->BlendInTime,
        AnimationProfile->BlendOutTime,
        1.0f,
        1,
        -1.0f,
        0.0f);
    if (!DynamicMontage)
    {
        return false;
    }

    if (bTerminal)
    {
        DynamicMontage->bEnableAutoBlendOut = false;
        if (FAnimMontageInstance* MontageInstance = AnimInstance->GetActiveInstanceForMontage(DynamicMontage))
        {
            MontageInstance->bEnableAutoBlendOut = false;
        }
        bDefeated = true;
    }
    UE_LOG(LogTamerAnimationDriver, Verbose,
        TEXT("TAMER_ANIMATION_PLAY Owner=%s Profile=%s Animation=%s Terminal=%s"),
        *GetNameSafe(GetOwner()), *GetNameSafe(AnimationProfile),
        *GetNameSafe(Animation), bTerminal ? TEXT("true") : TEXT("false"));
    return true;
}

bool UTamerAnimationDriverComponent::PlayCommand()
{
    if (!CommandAnimation)
    {
        LoadAnimations();
    }
    return PlayOneShot(CommandAnimation);
}

bool UTamerAnimationDriverComponent::PlaySkill1()
{
    if (!Skill1Animation)
    {
        LoadAnimations();
    }
    return PlayOneShot(Skill1Animation);
}

bool UTamerAnimationDriverComponent::PlaySkill2()
{
    if (!Skill2Animation)
    {
        LoadAnimations();
    }
    return PlayOneShot(Skill2Animation);
}

bool UTamerAnimationDriverComponent::PlayHit()
{
    if (!HitAnimation)
    {
        LoadAnimations();
    }
    return PlayOneShot(HitAnimation);
}

bool UTamerAnimationDriverComponent::PlayDeath()
{
    if (!DeathAnimation)
    {
        LoadAnimations();
    }
    return PlayOneShot(DeathAnimation, true);
}
