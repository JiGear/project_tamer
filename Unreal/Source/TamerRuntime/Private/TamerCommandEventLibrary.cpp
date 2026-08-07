#include "TamerCommandEventLibrary.h"

#include "GameFramework/Actor.h"

namespace
{
void CopyRecipients(const TArray<AActor*>& Source, TArray<TObjectPtr<AActor>>& Destination)
{
    Destination.Reset(Source.Num());
    for (AActor* Recipient : Source)
    {
        Destination.Add(Recipient);
    }
}

FText InvalidReason(const TCHAR* Message)
{
    return FText::FromString(Message);
}
}

FTamerCommandEvent UTamerCommandEventLibrary::MakeAttackCommandEvent(
    const TArray<AActor*>& Recipients,
    ETamerRecipientScope RecipientScope,
    AActor* CommandTargetActor)
{
    FTamerCommandEvent Event;
    Event.CommandType = ETamerCommandType::Attack;
    Event.RecipientScope = RecipientScope;
    CopyRecipients(Recipients, Event.Recipients);
    Event.CommandTargetType = ETamerCommandTargetType::Enemy;
    Event.CommandTargetActor = CommandTargetActor;
    Event.CommandTargetPosition = IsValid(CommandTargetActor)
        ? CommandTargetActor->GetActorLocation()
        : FVector::ZeroVector;
    return Event;
}

FTamerCommandEvent UTamerCommandEventLibrary::MakeAttackCommandEventForSelection(
    const TArray<AActor*>& PartyMembers,
    int32 SelectedPartyIndex,
    AActor* CommandTargetActor)
{
    TArray<AActor*> ResolvedRecipients;
    ETamerRecipientScope Scope = ETamerRecipientScope::Team;

    if (SelectedPartyIndex >= 0)
    {
        Scope = ETamerRecipientScope::Single;
        if (PartyMembers.IsValidIndex(SelectedPartyIndex)
            && IsValid(PartyMembers[SelectedPartyIndex]))
        {
            ResolvedRecipients.Add(PartyMembers[SelectedPartyIndex]);
        }
    }
    else
    {
        ResolvedRecipients.Reserve(PartyMembers.Num());
        for (AActor* PartyMember : PartyMembers)
        {
            if (IsValid(PartyMember))
            {
                ResolvedRecipients.AddUnique(PartyMember);
            }
        }
    }

    return MakeAttackCommandEvent(ResolvedRecipients, Scope, CommandTargetActor);
}

bool UTamerCommandEventLibrary::IsSelectedCommandRecipient(
    int32 SelectedPartyIndex,
    int32 CandidatePartyIndex)
{
    return SelectedPartyIndex < 0 || SelectedPartyIndex == CandidatePartyIndex;
}

FTamerCommandEvent UTamerCommandEventLibrary::MakeFollowCommandEvent(
    const TArray<AActor*>& Recipients,
    ETamerRecipientScope RecipientScope,
    AActor* TrainerActor)
{
    FTamerCommandEvent Event;
    Event.CommandType = ETamerCommandType::Follow;
    Event.RecipientScope = RecipientScope;
    CopyRecipients(Recipients, Event.Recipients);
    Event.CommandTargetType = ETamerCommandTargetType::Trainer;
    Event.CommandTargetActor = TrainerActor;
    Event.CommandTargetPosition = IsValid(TrainerActor)
        ? TrainerActor->GetActorLocation()
        : FVector::ZeroVector;
    return Event;
}

bool UTamerCommandEventLibrary::IsCommandEventWellFormed(
    const FTamerCommandEvent& CommandEvent,
    FText& FailureReason)
{
    FailureReason = FText::GetEmpty();
    if (CommandEvent.Recipients.IsEmpty())
    {
        FailureReason = InvalidReason(TEXT("Command event has no recipients."));
        return false;
    }

    TSet<const AActor*> UniqueRecipients;
    for (const AActor* Recipient : CommandEvent.Recipients)
    {
        if (!IsValid(Recipient))
        {
            FailureReason = InvalidReason(TEXT("Command event contains an invalid recipient."));
            return false;
        }
        if (UniqueRecipients.Contains(Recipient))
        {
            FailureReason = InvalidReason(TEXT("Command event contains a duplicate recipient."));
            return false;
        }
        UniqueRecipients.Add(Recipient);
    }

    if (CommandEvent.RecipientScope == ETamerRecipientScope::Single
        && CommandEvent.Recipients.Num() != 1)
    {
        FailureReason = InvalidReason(TEXT("Single-scope command must have exactly one recipient."));
        return false;
    }

    const bool bActorTargetRequired =
        CommandEvent.CommandTargetType == ETamerCommandTargetType::Enemy
        || CommandEvent.CommandTargetType == ETamerCommandTargetType::Trainer
        || CommandEvent.CommandTargetType == ETamerCommandTargetType::AllyMonster
        || CommandEvent.CommandTargetType == ETamerCommandTargetType::Self;
    if (bActorTargetRequired && !IsValid(CommandEvent.CommandTargetActor))
    {
        FailureReason = InvalidReason(TEXT("Command target type requires a valid target actor."));
        return false;
    }

    if (CommandEvent.CommandTargetType == ETamerCommandTargetType::None
        && IsValid(CommandEvent.CommandTargetActor))
    {
        FailureReason = InvalidReason(TEXT("None target type cannot carry a target actor."));
        return false;
    }

    return true;
}
