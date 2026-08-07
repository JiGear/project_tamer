#include "TamerCommandSchemaAuditCommandlet.h"

#include "GameFramework/Actor.h"
#include "TamerCommandArtComponent.h"
#include "TamerCommandEventLibrary.h"
#include "TamerCommandTypes.h"
#include "UObject/UnrealType.h"

#include <initializer_list>

namespace
{
bool CheckEnum(const TCHAR* Label, const UEnum* Enum, std::initializer_list<const TCHAR*> Expected)
{
    int32 Index = 0;
    for (const TCHAR* ExpectedName : Expected)
    {
        if (!Enum || Enum->GetNameStringByIndex(Index) != ExpectedName)
        {
            UE_LOG(LogTemp, Error, TEXT("TAMER_COMMAND_SCHEMA_ENUM_FAILED Enum=%s Index=%d Expected=%s Actual=%s"),
                Label, Index, ExpectedName,
                Enum ? *Enum->GetNameStringByIndex(Index) : TEXT("<missing>"));
            return false;
        }
        ++Index;
    }
    UE_LOG(LogTemp, Display, TEXT("TAMER_COMMAND_SCHEMA_ENUM_OK Enum=%s Entries=%d"), Label, Index);
    return true;
}

bool CheckStruct()
{
    UScriptStruct* Struct = FTamerCommandEvent::StaticStruct();
    const FEnumProperty* CommandType = FindFProperty<FEnumProperty>(Struct, TEXT("CommandType"));
    const FEnumProperty* RecipientScope = FindFProperty<FEnumProperty>(Struct, TEXT("RecipientScope"));
    const FArrayProperty* Recipients = FindFProperty<FArrayProperty>(Struct, TEXT("Recipients"));
    const FEnumProperty* TargetType = FindFProperty<FEnumProperty>(Struct, TEXT("CommandTargetType"));
    const FObjectPropertyBase* TargetActor = FindFProperty<FObjectPropertyBase>(Struct, TEXT("CommandTargetActor"));
    const FStructProperty* TargetPosition = FindFProperty<FStructProperty>(Struct, TEXT("CommandTargetPosition"));
    const FStructProperty* ContextTags = FindFProperty<FStructProperty>(Struct, TEXT("ContextTags"));
    const FObjectPropertyBase* RecipientInner = Recipients
        ? CastField<FObjectPropertyBase>(Recipients->Inner)
        : nullptr;

    const bool bValid = CommandType
        && CommandType->GetEnum() == StaticEnum<ETamerCommandType>()
        && RecipientScope
        && RecipientScope->GetEnum() == StaticEnum<ETamerRecipientScope>()
        && RecipientInner
        && RecipientInner->PropertyClass == AActor::StaticClass()
        && TargetType
        && TargetType->GetEnum() == StaticEnum<ETamerCommandTargetType>()
        && TargetActor
        && TargetActor->PropertyClass == AActor::StaticClass()
        && TargetPosition
        && TargetPosition->Struct == TBaseStructure<FVector>::Get()
        && ContextTags
        && ContextTags->Struct == FGameplayTagContainer::StaticStruct();
    if (!bValid)
    {
        UE_LOG(LogTemp, Error, TEXT("TAMER_COMMAND_SCHEMA_STRUCT_FAILED Struct=FTamerCommandEvent"));
        return false;
    }

    int32 FieldCount = 0;
    for (TFieldIterator<FProperty> It(Struct); It; ++It)
    {
        ++FieldCount;
    }
    if (FieldCount != 7)
    {
        UE_LOG(LogTemp, Error, TEXT("TAMER_COMMAND_SCHEMA_FIELD_COUNT_FAILED Expected=7 Actual=%d"), FieldCount);
        return false;
    }

    UE_LOG(LogTemp, Display, TEXT("TAMER_COMMAND_SCHEMA_STRUCT_OK Struct=FTamerCommandEvent Fields=7"));
    return true;
}

bool CheckLibraryMappings()
{
    const TArray<AActor*> NoRecipients;
    const FTamerCommandEvent Attack = UTamerCommandEventLibrary::MakeAttackCommandEvent(
        NoRecipients, ETamerRecipientScope::Team, nullptr);
    const FTamerCommandEvent Follow = UTamerCommandEventLibrary::MakeFollowCommandEvent(
        NoRecipients, ETamerRecipientScope::Single, nullptr);
    AActor* PartyMemberA = NewObject<AActor>();
    AActor* PartyMemberB = NewObject<AActor>();
    const TArray<AActor*> PartyMembers = { PartyMemberA, PartyMemberB };
    const FTamerCommandEvent SelectedAttack =
        UTamerCommandEventLibrary::MakeAttackCommandEventForSelection(
            PartyMembers, 1, PartyMemberA);
    const FTamerCommandEvent TeamAttack =
        UTamerCommandEventLibrary::MakeAttackCommandEventForSelection(
            PartyMembers, -1, PartyMemberA);
    FText FailureReason;
    const bool bValid = Attack.CommandType == ETamerCommandType::Attack
        && Attack.RecipientScope == ETamerRecipientScope::Team
        && Attack.CommandTargetType == ETamerCommandTargetType::Enemy
        && Follow.CommandType == ETamerCommandType::Follow
        && Follow.RecipientScope == ETamerRecipientScope::Single
        && Follow.CommandTargetType == ETamerCommandTargetType::Trainer
        && SelectedAttack.RecipientScope == ETamerRecipientScope::Single
        && SelectedAttack.Recipients.Num() == 1
        && SelectedAttack.Recipients[0] == PartyMemberB
        && TeamAttack.RecipientScope == ETamerRecipientScope::Team
        && TeamAttack.Recipients.Num() == 2
        && UTamerCommandEventLibrary::IsSelectedCommandRecipient(-1, 0)
        && UTamerCommandEventLibrary::IsSelectedCommandRecipient(1, 1)
        && !UTamerCommandEventLibrary::IsSelectedCommandRecipient(1, 0)
        && !UTamerCommandEventLibrary::IsCommandEventWellFormed(Attack, FailureReason)
        && !FailureReason.IsEmpty();
    if (bValid)
    {
        UE_LOG(LogTemp, Display,
            TEXT("TAMER_COMMAND_SCHEMA_LIBRARY_OK Attack=Enemy Follow=Trainer Selection=1 Team=2 EmptyRejected=true"));
    }
    else
    {
        UE_LOG(LogTemp, Error,
            TEXT("TAMER_COMMAND_SCHEMA_LIBRARY_FAILED Attack=Enemy Follow=Trainer EmptyRejected=%s"),
            FailureReason.IsEmpty() ? TEXT("false") : TEXT("true"));
    }
    return bValid;
}

bool CheckCommandArtComponent()
{
    UTamerCommandArtComponent* Component = NewObject<UTamerCommandArtComponent>();
    if (!Component)
    {
        UE_LOG(LogTemp, Error, TEXT("TAMER_COMMAND_ART_COMPONENT_FAILED Create=false"));
        return false;
    }

    Component->InitializeForPartySlot(0);
    const bool bSlot0 = Component->GetInstanceLabel() == TEXT("Wolf A")
        && Component->GetOwnedCommandArts().Num() == 1
        && Component->HasCommandArt(ETamerCommandArt::WindRush)
        && !Component->HasCommandArt(ETamerCommandArt::PackHowl);
    Component->InitializeForPartySlot(1);
    const bool bSlot1 = Component->GetInstanceLabel() == TEXT("Wolf B")
        && Component->GetOwnedCommandArts().Num() == 2
        && Component->HasCommandArt(ETamerCommandArt::WindRush)
        && Component->HasCommandArt(ETamerCommandArt::PackHowl);
    Component->InitializeForPartySlot(2);
    const bool bOtherSlot = Component->GetInstanceLabel().IsNone()
        && Component->GetOwnedCommandArts().IsEmpty();
    const bool bValid = bSlot0 && bSlot1 && bOtherSlot;
    if (bValid)
    {
        UE_LOG(LogTemp, Display,
            TEXT("TAMER_COMMAND_ART_COMPONENT_OK Slot0=true Slot1=true Other=true"));
    }
    else
    {
        UE_LOG(LogTemp, Error,
            TEXT("TAMER_COMMAND_ART_COMPONENT_FAILED Slot0=%s Slot1=%s Other=%s"),
            bSlot0 ? TEXT("true") : TEXT("false"),
            bSlot1 ? TEXT("true") : TEXT("false"),
            bOtherSlot ? TEXT("true") : TEXT("false"));
    }
    return bValid;
}
}

UTamerCommandSchemaAuditCommandlet::UTamerCommandSchemaAuditCommandlet()
{
    IsClient = false;
    IsEditor = true;
    IsServer = false;
    LogToConsole = true;
}

int32 UTamerCommandSchemaAuditCommandlet::Main(const FString& Params)
{
    const bool bValid =
        CheckEnum(TEXT("ETamerCommandType"), StaticEnum<ETamerCommandType>(),
            { TEXT("Attack"), TEXT("Defend"), TEXT("Follow"), TEXT("Move") })
        && CheckEnum(TEXT("ETamerRecipientScope"), StaticEnum<ETamerRecipientScope>(),
            { TEXT("Single"), TEXT("Team") })
        && CheckEnum(TEXT("ETamerCommandTargetType"), StaticEnum<ETamerCommandTargetType>(),
            { TEXT("Enemy"), TEXT("Trainer"), TEXT("AllyMonster"), TEXT("Self"), TEXT("Position"), TEXT("None") })
        && CheckEnum(TEXT("ETamerCommandArt"), StaticEnum<ETamerCommandArt>(),
            { TEXT("WindRush"), TEXT("PackHowl") })
        && CheckStruct()
        && CheckLibraryMappings()
        && CheckCommandArtComponent();
    UE_LOG(LogTemp, Display, TEXT("TAMER_COMMAND_SCHEMA_SUMMARY Valid=%s"), bValid ? TEXT("true") : TEXT("false"));
    return bValid ? 0 : 1;
}
