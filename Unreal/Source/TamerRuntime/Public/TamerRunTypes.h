#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "TamerRunTypes.generated.h"

UENUM(BlueprintType)
enum class ETamerRunNodeType : uint8
{
    Start,
    Battle,
    Elite,
    Event,
    Rest,
    Augment,
    Boss
};

UENUM(BlueprintType)
enum class ETamerElement : uint8
{
    Neutral,
    Grass,
    Fire,
    Water
};

UENUM(BlueprintType)
enum class ETamerMonsterFunction : uint8
{
    Vanguard,
    Striker,
    Ranger,
    Debuffer,
    Mender
};

UENUM(BlueprintType)
enum class ETamerMonsterOrigin : uint8
{
    Critter,
    Beast,
    Avian,
    Aqua,
    Slime,
    Iron,
    Spirit,
    Boss
};

UENUM(BlueprintType)
enum class ETamerMonsterTier : uint8
{
    C,
    B,
    A,
    S,
    SS
};

UENUM(BlueprintType)
enum class ETamerEvolutionType : uint8
{
    Branch,
    Linear,
    Terminal
};

UENUM(BlueprintType)
enum class ETamerRunPhase : uint8
{
    Map,
    Combat,
    Event,
    Rest,
    Augment,
    Boss,
    Complete
};

USTRUCT(BlueprintType)
struct TAMERRUNTIME_API FTamerPrototypeMonster : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run", meta=(DataTableImportOptional))
    FName MonsterId = NAME_None;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    FText DisplayName;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    ETamerElement Element = ETamerElement::Neutral;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Run")
    ETamerMonsterOrigin Origin = ETamerMonsterOrigin::Critter;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    ETamerMonsterFunction Function = ETamerMonsterFunction::Striker;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Run")
    ETamerMonsterTier Tier = ETamerMonsterTier::C;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Run")
    int32 Cost = 1;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Run")
    bool Hidden = false;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    int32 BaseHP = 100;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    int32 BaseAttack = 10;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    float AttackRange = 150.0f;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    float MoveSpeed = 500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Run")
    ETamerEvolutionType EvoType = ETamerEvolutionType::Linear;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Run")
    FName Skill1 = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Run")
    FName Skill2 = NAME_None;
};

USTRUCT(BlueprintType)
struct TAMERRUNTIME_API FTamerPrototypeZone : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run", meta=(DataTableImportOptional))
    FName ZoneId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Run")
    FText DisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Run")
    ETamerElement Element = ETamerElement::Neutral;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Run")
    int32 Depth = 0;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Run")
    ETamerRunNodeType NodeType = ETamerRunNodeType::Battle;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Run")
    FString MonsterSet;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Run")
    FName BossRow = NAME_None;
};

USTRUCT(BlueprintType)
struct TAMERRUNTIME_API FTamerRunMapNode
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    FName NodeId = NAME_None;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    FText DisplayName;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    int32 Depth = 0;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    ETamerRunNodeType NodeType = ETamerRunNodeType::Battle;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    ETamerElement Element = ETamerElement::Neutral;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    FName ZoneId = NAME_None;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    FName EventId = NAME_None;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    TArray<FName> OutgoingNodeIds;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    bool bResolved = false;
};

USTRUCT(BlueprintType)
struct TAMERRUNTIME_API FTamerRunEventChoice
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    FName ChoiceId = NAME_None;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    FText Label;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    FText Preview;
};

USTRUCT(BlueprintType)
struct TAMERRUNTIME_API FTamerRunEventDefinition
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    FName EventId = NAME_None;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    FText Title;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    FText Body;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    TArray<FTamerRunEventChoice> Choices;
};

USTRUCT(BlueprintType)
struct TAMERRUNTIME_API FTamerRunResolution
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    bool bSucceeded = false;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    FText Summary;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    int32 GoldDelta = 0;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    FName GrantedAugment = NAME_None;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    bool bPartyRestored = false;
};

USTRUCT(BlueprintType)
struct TAMERRUNTIME_API FTamerRunState
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    int32 RunSeed = 0;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    ETamerRunPhase Phase = ETamerRunPhase::Map;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    FName CurrentNodeId = NAME_None;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    TArray<FName> ReachableNodeIds;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    TArray<FName> PendingEncounterMonsterIds;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    int32 Gold = 0;

    UPROPERTY(BlueprintReadOnly, Category="Tamer|Run")
    TArray<FName> AugmentsOwned;
};
