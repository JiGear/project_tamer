#include "TamerCommandArtComponent.h"

#include "GameFramework/Actor.h"
#include "TamerCommandEventLibrary.h"

UTamerCommandArtComponent::UTamerCommandArtComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UTamerCommandArtComponent::InitializeForPartySlot(int32 PartySlotIndex)
{
    InstanceLabel = NAME_None;
    OwnedCommandArts.Reset();
    ResetWindRushCooldown();

    if (PartySlotIndex == 0)
    {
        InstanceLabel = TEXT("Wolf A");
        OwnedCommandArts.Add(ETamerCommandArt::WindRush);
    }
    else if (PartySlotIndex == 1)
    {
        InstanceLabel = TEXT("Wolf B");
        OwnedCommandArts.Add(ETamerCommandArt::WindRush);
        OwnedCommandArts.Add(ETamerCommandArt::PackHowl);
    }
}

bool UTamerCommandArtComponent::HasCommandArt(ETamerCommandArt CommandArt) const
{
    return OwnedCommandArts.Contains(CommandArt);
}

FTamerWindRushExecution UTamerCommandArtComponent::TryBeginWindRush(
    const FTamerCommandEvent& CommandEvent,
    bool bIsDown)
{
    FTamerWindRushExecution Execution;
    AActor* OwnerActor = GetOwner();
    if (!IsValid(OwnerActor) || bIsDown || !HasCommandArt(ETamerCommandArt::WindRush))
    {
        return Execution;
    }

    FText FailureReason;
    if (!UTamerCommandEventLibrary::IsCommandEventWellFormed(CommandEvent, FailureReason)
        || CommandEvent.CommandType != ETamerCommandType::Attack
        || CommandEvent.RecipientScope != ETamerRecipientScope::Single
        || !CommandEvent.Recipients.Contains(OwnerActor)
        || CommandEvent.CommandTargetType != ETamerCommandTargetType::Enemy
        || !IsValid(CommandEvent.CommandTargetActor)
        || CommandEvent.CommandTargetActor == OwnerActor)
    {
        return Execution;
    }

    FVector HorizontalDelta = CommandEvent.CommandTargetActor->GetActorLocation()
        - OwnerActor->GetActorLocation();
    HorizontalDelta.Z = 0.0f;
    const float DistanceSquared = HorizontalDelta.SizeSquared();
    if (DistanceSquared <= KINDA_SMALL_NUMBER
        || DistanceSquared > FMath::Square(WindRushMaxRange))
    {
        return Execution;
    }

    const float CooldownRemaining = GetWindRushCooldownRemaining();
    if (CooldownRemaining > 0.0f)
    {
        Execution.Result = ETamerWindRushAttemptResult::Cooldown;
        Execution.TargetActor = CommandEvent.CommandTargetActor;
        Execution.CooldownRemaining = CooldownRemaining;
        return Execution;
    }

    const UWorld* World = GetWorld();
    if (!World)
    {
        return Execution;
    }

    WindRushCooldownEndTime = World->GetTimeSeconds() + WindRushCooldownDuration;
    Execution.Result = ETamerWindRushAttemptResult::Triggered;
    Execution.TargetActor = CommandEvent.CommandTargetActor;
    Execution.LaunchVelocity = HorizontalDelta.GetSafeNormal() * WindRushHorizontalImpulse;
    Execution.BonusDamage = WindRushBonusDamage;
    Execution.VisualScale = WindRushVisualScale;
    Execution.PulseDuration = WindRushPulseDuration;
    return Execution;
}

bool UTamerCommandArtComponent::WasWindRushTriggered(
    const FTamerWindRushExecution& Execution)
{
    return Execution.Result == ETamerWindRushAttemptResult::Triggered;
}

float UTamerCommandArtComponent::GetWindRushCooldownRemaining() const
{
    const UWorld* World = GetWorld();
    return World
        ? FMath::Max(0.0f, WindRushCooldownEndTime - World->GetTimeSeconds())
        : 0.0f;
}

void UTamerCommandArtComponent::ResetWindRushCooldown()
{
    WindRushCooldownEndTime = 0.0f;
}
