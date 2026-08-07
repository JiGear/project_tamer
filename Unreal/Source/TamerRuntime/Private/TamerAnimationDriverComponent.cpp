#include "TamerAnimationDriverComponent.h"

#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimSequenceBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"

namespace
{
const FName DefaultSlotName(TEXT("DefaultSlot"));

template <typename T>
T* LoadAnimation(const TCHAR* ObjectPath)
{
    return LoadObject<T>(nullptr, ObjectPath);
}
}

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
    CommandAnimation = LoadAnimation<UAnimSequenceBase>(TEXT("/Game/Tamer/Characters/Trainer/Animations/AS_Trainer160_Command.AS_Trainer160_Command"));
    Skill1Animation = LoadAnimation<UAnimSequenceBase>(TEXT("/Game/Tamer/Characters/Trainer/Animations/AS_Trainer160_Skill1.AS_Trainer160_Skill1"));
    Skill2Animation = LoadAnimation<UAnimSequenceBase>(TEXT("/Game/Tamer/Characters/Trainer/Animations/AS_Trainer160_Skill2.AS_Trainer160_Skill2"));
    HitAnimation = LoadAnimation<UAnimSequenceBase>(TEXT("/Game/Tamer/Characters/Trainer/Animations/AS_Trainer160_Hit.AS_Trainer160_Hit"));
    DeathAnimation = LoadAnimation<UAnimSequenceBase>(TEXT("/Game/Tamer/Characters/Trainer/Animations/AS_Trainer160_Death.AS_Trainer160_Death"));
}

bool UTamerAnimationDriverComponent::PlayOneShot(UAnimSequenceBase* Animation, bool bTerminal)
{
    if (bDefeated || !Animation || !ResolveDrivenMesh())
    {
        return false;
    }

    UAnimInstance* AnimInstance = DrivenMesh->GetAnimInstance();
    if (!AnimInstance)
    {
        return false;
    }

    UAnimMontage* DynamicMontage = AnimInstance->PlaySlotAnimationAsDynamicMontage(
        Animation,
        DefaultSlotName,
        0.10f,
        0.15f,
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
