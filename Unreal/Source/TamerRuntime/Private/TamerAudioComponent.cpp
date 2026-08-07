#include "TamerAudioComponent.h"

#include "Components/SceneComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "TamerAudioProfile.h"

UTamerAudioComponent::UTamerAudioComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UTamerAudioComponent::BeginPlay()
{
    Super::BeginPlay();
    BindMovementEvents();
    ResetFootstepCadence();
}

bool UTamerAudioComponent::SetAudioProfile(UTamerAudioProfile* InProfile)
{
    AudioProfile = InProfile;
    BindMovementEvents();
    ResetFootstepCadence();
    return AudioProfile != nullptr;
}

void UTamerAudioComponent::BindMovementEvents()
{
    if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
    {
        Character->OnCharacterMovementUpdated.RemoveDynamic(this, &UTamerAudioComponent::HandleMovementUpdated);
        Character->OnCharacterMovementUpdated.AddDynamic(this, &UTamerAudioComponent::HandleMovementUpdated);
        Character->LandedDelegate.RemoveDynamic(this, &UTamerAudioComponent::HandleLanded);
        Character->LandedDelegate.AddDynamic(this, &UTamerAudioComponent::HandleLanded);
    }
}

void UTamerAudioComponent::ResetFootstepCadence()
{
    AccumulatedFootstepDistance = 0.0f;
    LastFootstepTime = -BIG_NUMBER;
}

USoundBase* UTamerAudioComponent::ResolveSound(ETamerAudioEvent AudioEvent) const
{
    if (!AudioProfile)
    {
        return nullptr;
    }

    switch (AudioEvent)
    {
    case ETamerAudioEvent::Footstep: return AudioProfile->Footstep.LoadSynchronous();
    case ETamerAudioEvent::Land: return AudioProfile->Land.LoadSynchronous();
    case ETamerAudioEvent::Command: return AudioProfile->Command.LoadSynchronous();
    case ETamerAudioEvent::BasicAttack: return AudioProfile->BasicAttack.LoadSynchronous();
    case ETamerAudioEvent::Skill1: return AudioProfile->Skill1.LoadSynchronous();
    case ETamerAudioEvent::Skill2: return AudioProfile->Skill2.LoadSynchronous();
    case ETamerAudioEvent::Hit: return AudioProfile->Hit.LoadSynchronous();
    case ETamerAudioEvent::DownDeath: return AudioProfile->DownDeath.LoadSynchronous();
    case ETamerAudioEvent::Revive: return AudioProfile->Revive.LoadSynchronous();
    case ETamerAudioEvent::UIConfirm: return AudioProfile->UIConfirm.LoadSynchronous();
    case ETamerAudioEvent::WaveTransition: return AudioProfile->WaveTransition.LoadSynchronous();
    case ETamerAudioEvent::RouteTransition: return AudioProfile->RouteTransition.LoadSynchronous();
    default: return nullptr;
    }
}

bool UTamerAudioComponent::PlayAudioEvent(ETamerAudioEvent AudioEvent)
{
    USoundBase* Sound = ResolveSound(AudioEvent);
    if (!Sound || !GetOwner())
    {
        return false;
    }

    if (USceneComponent* RootComponent = GetOwner()->GetRootComponent())
    {
        UGameplayStatics::SpawnSoundAttached(Sound, RootComponent);
        return true;
    }

    if (UWorld* World = GetWorld())
    {
        UGameplayStatics::PlaySoundAtLocation(World, Sound, GetOwner()->GetActorLocation());
        return true;
    }
    return false;
}

bool UTamerAudioComponent::PlayFootstep() { return PlayAudioEvent(ETamerAudioEvent::Footstep); }
bool UTamerAudioComponent::PlayLand() { return PlayAudioEvent(ETamerAudioEvent::Land); }
bool UTamerAudioComponent::PlayCommand() { return PlayAudioEvent(ETamerAudioEvent::Command); }
bool UTamerAudioComponent::PlayBasicAttack() { return PlayAudioEvent(ETamerAudioEvent::BasicAttack); }
bool UTamerAudioComponent::PlaySkill1() { return PlayAudioEvent(ETamerAudioEvent::Skill1); }
bool UTamerAudioComponent::PlaySkill2() { return PlayAudioEvent(ETamerAudioEvent::Skill2); }
bool UTamerAudioComponent::PlayHit() { return PlayAudioEvent(ETamerAudioEvent::Hit); }
bool UTamerAudioComponent::PlayDownDeath() { return PlayAudioEvent(ETamerAudioEvent::DownDeath); }
bool UTamerAudioComponent::PlayRevive() { return PlayAudioEvent(ETamerAudioEvent::Revive); }
bool UTamerAudioComponent::PlayUIConfirm() { return PlayAudioEvent(ETamerAudioEvent::UIConfirm); }
bool UTamerAudioComponent::PlayWaveTransition() { return PlayAudioEvent(ETamerAudioEvent::WaveTransition); }
bool UTamerAudioComponent::PlayRouteTransition() { return PlayAudioEvent(ETamerAudioEvent::RouteTransition); }

void UTamerAudioComponent::HandleMovementUpdated(float DeltaSeconds, FVector OldLocation, FVector OldVelocity)
{
    const ACharacter* Character = Cast<ACharacter>(GetOwner());
    const UCharacterMovementComponent* Movement = Character ? Character->GetCharacterMovement() : nullptr;
    if (!Character || !Movement || !Movement->IsMovingOnGround() || Movement->bJustTeleported || !AudioProfile)
    {
        ResetFootstepCadence();
        return;
    }

    const float HorizontalSpeed = Character->GetVelocity().Size2D();
    const float HorizontalTravel = FVector::Dist2D(OldLocation, Character->GetActorLocation());
    const float Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
    if (HorizontalSpeed < AudioProfile->MinimumFootstepSpeed)
    {
        return;
    }

    AccumulatedFootstepDistance += HorizontalTravel;
    if (AccumulatedFootstepDistance >= AudioProfile->FootstepDistance
        && Now - LastFootstepTime >= AudioProfile->MinimumFootstepInterval)
    {
        PlayFootstep();
        AccumulatedFootstepDistance = FMath::Max(0.0f, AccumulatedFootstepDistance - AudioProfile->FootstepDistance);
        LastFootstepTime = Now;
    }
}

void UTamerAudioComponent::HandleLanded(const FHitResult& Hit)
{
    ResetFootstepCadence();
    PlayLand();
}
