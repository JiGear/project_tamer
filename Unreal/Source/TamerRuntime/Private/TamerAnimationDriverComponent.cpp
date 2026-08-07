#include "TamerAnimationDriverComponent.h"

#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimSequenceBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TamerAnimationProfile.h"
#include "TamerAudioComponent.h"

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
    BindMovementEvents();
    if (const ACharacter* Character = Cast<ACharacter>(GetOwner()); Character && Character->GetCharacterMovement()->IsFalling())
    {
        PlayJump();
    }
    else
    {
        ResumeLocomotion();
    }
}

bool UTamerAnimationDriverComponent::SetAnimationProfile(UTamerAnimationProfile* InProfile)
{
    AnimationProfile = InProfile;
    bDefeated = false;
    LoadAnimations();
    BindMovementUpdated();
    BindMovementEvents();
    if (const ACharacter* Character = Cast<ACharacter>(GetOwner()); Character && Character->GetCharacterMovement()->IsFalling())
    {
        PlayJump();
    }
    else
    {
        ResumeLocomotion();
    }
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
    JumpAnimation = AnimationProfile ? AnimationProfile->Jump.LoadSynchronous() : nullptr;
    CommandAnimation = AnimationProfile ? AnimationProfile->Command.LoadSynchronous() : nullptr;
    Skill1Animation = AnimationProfile ? AnimationProfile->Skill1.LoadSynchronous() : nullptr;
    Skill2Animation = AnimationProfile ? AnimationProfile->Skill2.LoadSynchronous() : nullptr;
    HitAnimation = AnimationProfile ? AnimationProfile->Hit.LoadSynchronous() : nullptr;
    DeathAnimation = AnimationProfile ? AnimationProfile->Death.LoadSynchronous() : nullptr;
}

void UTamerAnimationDriverComponent::BindMovementEvents()
{
    if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
    {
        Character->MovementModeChangedDelegate.RemoveDynamic(this, &UTamerAnimationDriverComponent::HandleMovementModeChanged);
        Character->MovementModeChangedDelegate.AddDynamic(this, &UTamerAnimationDriverComponent::HandleMovementModeChanged);
        Character->LandedDelegate.RemoveDynamic(this, &UTamerAnimationDriverComponent::HandleLanded);
        Character->LandedDelegate.AddDynamic(this, &UTamerAnimationDriverComponent::HandleLanded);
    }
}

void UTamerAnimationDriverComponent::BindMovementUpdated()
{
    if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
    {
        Character->OnCharacterMovementUpdated.RemoveDynamic(this, &UTamerAnimationDriverComponent::HandleMovementUpdated);
        Character->OnCharacterMovementUpdated.AddDynamic(this, &UTamerAnimationDriverComponent::HandleMovementUpdated);
    }
}

void UTamerAnimationDriverComponent::PlayLocomotion(bool bShouldMove)
{
    if (bDefeated || bAirborne || !ResolveDrivenMesh())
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

void UTamerAnimationDriverComponent::PlayJump()
{
    if (bDefeated || !JumpAnimation || !ResolveDrivenMesh())
    {
        return;
    }
    bAirborne = true;
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(OneShotTimerHandle);
    }
    DrivenMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
    DrivenMesh->PlayAnimation(JumpAnimation, false);
    UE_LOG(LogTamerAnimationDriver, Verbose,
        TEXT("TAMER_ANIMATION_JUMP Owner=%s Animation=%s"),
        *GetNameSafe(GetOwner()), *GetNameSafe(JumpAnimation));
}

void UTamerAnimationDriverComponent::ResumeLocomotion()
{
    if (const ACharacter* Character = Cast<ACharacter>(GetOwner()))
    {
        if (const UCharacterMovementComponent* Movement = Character->GetCharacterMovement(); Movement && Movement->IsFalling())
        {
            return;
        }
        bAirborne = false;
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
    if (bDefeated || bAirborne || !GetWorld() || GetWorld()->GetTimerManager().IsTimerActive(OneShotTimerHandle))
    {
        return;
    }

    const ACharacter* Character = Cast<ACharacter>(GetOwner());
    if (Character)
    {
        if (const UCharacterMovementComponent* Movement = Character->GetCharacterMovement(); Movement && Movement->IsFalling())
        {
            PlayJump();
            return;
        }
        const bool bShouldMove = Character->GetVelocity().SizeSquared2D() > 1.0f;
        if (bShouldMove != bPlayingMove)
        {
            PlayLocomotion(bShouldMove);
        }
    }
}

void UTamerAnimationDriverComponent::HandleMovementModeChanged(
    ACharacter* Character, EMovementMode PreviousMovementMode, uint8 PreviousCustomMode)
{
    if (!Character || Character != GetOwner() || bDefeated)
    {
        return;
    }
    const UCharacterMovementComponent* Movement = Character->GetCharacterMovement();
    if (Movement && Movement->IsFalling())
    {
        PlayJump();
    }
    else
    {
        ResumeLocomotion();
    }
}

void UTamerAnimationDriverComponent::HandleLanded(const FHitResult& Hit)
{
    if (!bDefeated)
    {
        bAirborne = false;
        ResumeLocomotion();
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
    const bool bPlayed = PlayOneShot(CommandAnimation);
    if (bPlayed)
    {
        if (UTamerAudioComponent* Audio = GetOwner() ? GetOwner()->FindComponentByClass<UTamerAudioComponent>() : nullptr)
        {
            Audio->PlayCommand();
        }
    }
    return bPlayed;
}

bool UTamerAnimationDriverComponent::PlaySkill1()
{
    if (!Skill1Animation)
    {
        LoadAnimations();
    }
    const bool bPlayed = PlayOneShot(Skill1Animation);
    if (bPlayed)
    {
        if (UTamerAudioComponent* Audio = GetOwner() ? GetOwner()->FindComponentByClass<UTamerAudioComponent>() : nullptr)
        {
            Audio->PlaySkill1();
        }
    }
    return bPlayed;
}

bool UTamerAnimationDriverComponent::PlaySkill2()
{
    if (!Skill2Animation)
    {
        LoadAnimations();
    }
    const bool bPlayed = PlayOneShot(Skill2Animation);
    if (bPlayed)
    {
        if (UTamerAudioComponent* Audio = GetOwner() ? GetOwner()->FindComponentByClass<UTamerAudioComponent>() : nullptr)
        {
            Audio->PlaySkill2();
        }
    }
    return bPlayed;
}

bool UTamerAnimationDriverComponent::PlayHit()
{
    if (!HitAnimation)
    {
        LoadAnimations();
    }
    const bool bPlayed = PlayOneShot(HitAnimation);
    if (bPlayed)
    {
        if (UTamerAudioComponent* Audio = GetOwner() ? GetOwner()->FindComponentByClass<UTamerAudioComponent>() : nullptr)
        {
            Audio->PlayHit();
        }
    }
    return bPlayed;
}

bool UTamerAnimationDriverComponent::PlayDeath()
{
    if (!DeathAnimation)
    {
        LoadAnimations();
    }
    const bool bPlayed = PlayOneShot(DeathAnimation, true);
    if (bPlayed)
    {
        if (UTamerAudioComponent* Audio = GetOwner() ? GetOwner()->FindComponentByClass<UTamerAudioComponent>() : nullptr)
        {
            Audio->PlayDownDeath();
        }
    }
    return bPlayed;
}
