#pragma once

#include "CoreMinimal.h"
#include "TamerSlimeLocomotion.generated.h"

UENUM()
enum class ETamerSlimeLocomotionPhase : uint8 { Contact, Launch, Air, Land, TurnCompression };

USTRUCT()
struct TAMERRUNTIME_API FTamerSlimeLocomotionConfig
{
    GENERATED_BODY()
    float PatrolDistance = 420.0f;
    float MaxSpeed = 115.0f;
    float Acceleration = 230.0f;
    float Deceleration = 330.0f;
    float TurnCompressionDuration = 0.14f;
    float StrideLength = 85.0f;
};

USTRUCT()
struct TAMERRUNTIME_API FTamerSlimeLocomotionState
{
    GENERATED_BODY()
    float Offset = 0.0f;
    float Speed = 0.0f;
    float StridePhase = 0.0f;
    float TurnElapsed = 0.0f;
    int8 Direction = 1;
    ETamerSlimeLocomotionPhase Phase = ETamerSlimeLocomotionPhase::Contact;
};

struct TAMERRUNTIME_API FTamerSlimeLocomotionOutput
{
    float Offset = 0.0f;
    float Speed = 0.0f;
    float StridePhase = 0.0f;
    float VerticalOffset = 0.0f;
    FVector VisualScale = FVector::OneVector;
    int8 Direction = 1;
    ETamerSlimeLocomotionPhase Phase = ETamerSlimeLocomotionPhase::Contact;
};

class TAMERRUNTIME_API FTamerSlimeLocomotion
{
public:
    static FTamerSlimeLocomotionOutput Step(const FTamerSlimeLocomotionConfig& Config, FTamerSlimeLocomotionState& State, float DeltaSeconds, bool bSuppressTravel = false);
};
