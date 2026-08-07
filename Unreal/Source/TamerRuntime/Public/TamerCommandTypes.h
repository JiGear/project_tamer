#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "TamerCommandTypes.generated.h"

class AActor;

UENUM(BlueprintType)
enum class ETamerCommandType : uint8
{
    Attack,
    Defend,
    Follow,
    Move
};

UENUM(BlueprintType)
enum class ETamerRecipientScope : uint8
{
    Single,
    Team
};

UENUM(BlueprintType)
enum class ETamerCommandTargetType : uint8
{
    Enemy,
    Trainer,
    AllyMonster,
    Self,
    Position,
    None
};

UENUM(BlueprintType)
enum class ETamerCommandArt : uint8
{
    WindRush,
    PackHowl
};

USTRUCT(BlueprintType)
struct TAMERRUNTIME_API FTamerCommandEvent
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Tamer|Command")
    ETamerCommandType CommandType = ETamerCommandType::Attack;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Tamer|Command")
    ETamerRecipientScope RecipientScope = ETamerRecipientScope::Single;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Tamer|Command")
    TArray<TObjectPtr<AActor>> Recipients;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Tamer|Command")
    ETamerCommandTargetType CommandTargetType = ETamerCommandTargetType::None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Tamer|Command")
    TObjectPtr<AActor> CommandTargetActor;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Tamer|Command")
    FVector CommandTargetPosition = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Tamer|Command")
    FGameplayTagContainer ContextTags;
};
