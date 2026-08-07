#include "TamerAnimationDriverComponent.h"

#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimSequenceBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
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
    BindMovementUpdated();
    ResumeLocomotion();
}

bool UTamerAnimationDriverComponent::SetAnimationProfile(UTamerAnimationProfile* InProfile)
{
    AnimationProfile = InProfile;
    bDefeated = false;
    LoadAnimations();
    BindMovementUpdated();
    ResumeLocomotion();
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
    IdleAnimation = AnimationProfile ? AnimationProfile->Idle.LoadSynchronous() : nullptr;
    MoveAnimation = AnimationProfile ? AnimationProfile->Move.LoadSynchronous() : nullptr;
    CommandAnimation = AnimationProfile ? AnimationProfile->Command.LoadSynchronous() : nullptr;
    Skill1Animation = AnimationProfile ? AnimationProfile->Skill1.LoadSynchronous() : nullptr;
    Skill2Animation = AnimationProfile ? AnimationProfile->Skill2.LoadSynchronous() : nullptr;
    HitAnimation = AnimationProfile ? AnimationProfile->Hit.LoadSynchronous() : nullptr;
    DeathAnimation = AnimationProfile ? AnimationProfile->Death.LoadSynchronous() : nullptr;
}

void UTamerAnimationDriverComponent::BindMovementUpdated()
{
    if (const ACharacter* Character = Cast<ACharacter>(GetOwner()))
    {
        if (UCharacterMovementComponent* Movement = Character->GetCharacterMovement())
        {
            Movement->OnMovementUpdated.RemoveDynamic(this, &UTamerAnimationDriverComponent::HandleMovementUpdated);
            Movement->OnMovementUpdated.AddDynamic(this, &UTamerAnimationDriverComponent::HandleMovementUpdated);
        }
    }
}

void UTamerAnimationDriverComponent::PlayLocomotion(bool bShouldMove)
{
    if (bDefeated || !ResolveDrivenMesh())
    {
        return;
    }

    UAnimSequenceBase* Locomotion = bShouldMove && MoveAnimation ? MoveAnimation : IdleAnimation;
    if (!Locomotion)
    {
        return;
    }

    bPlayingMove = bShouldMove && MoveAnimation != nullptr;
    DrivenMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
    DrivenMesh->PlayAnimation(Locomotion, true);
}

void UTamerAnimationDriverComponent::ResumeLocomotion()
{
    if (const ACharacter* Character = Cast<ACharacter>(GetOwner()))
    {
        PlayLocomotion(Character->GetVelocity().SizeSquared2D() > 1.0f);
    }
    else
    {
        PlayLocomotion(false);
    }
}

void UTamerAnimationDriverComponent::HandleMovementUpdated(
    float DeltaSeconds, FVector OldLocation, FVector OldVelocity)
{
    if (bDefeated || !GetWorld() || GetWorld()->GetTimerManager().IsTimerActive(OneShotTimerHandle))
    {
        return;
    }

    const ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (Character)
    {
        const bool bShouldMove = Character->GetVelocity().SizeSquared2D() > 1.0f;
        if (bShouldMove != bPlayingMove)
        {
            PlayLocomotion(bShouldMove);
        }
    }
}

void UTamerAnimationDriverComponent::HandleOneShotFinished()
{
    ResumeLocomotion();
}

bool UTamerAnimationDriverComponent::PlayOneShot(UAnimSequenceBase* Animation, bool bTerminal)
{
    if (bDefeated || !Animation || !ResolveDrivenMesh())
    {
        return false;
    }

    if (!AnimationProfile)
    {
        return false;
    }

    DrivenMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
    DrivenMesh->PlayAnimation(Animation, false);
    if (bTerminal)
    {
        bDefeated = true;
    }
    else if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().SetTimer(
            OneShotTimerHandle, this, &UTamerAnimationDriverComponent::HandleOneShotFinished,
            FMath::Max(Animation->GetPlayLength(), KINDA_SMALL_NUMBER), false);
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
