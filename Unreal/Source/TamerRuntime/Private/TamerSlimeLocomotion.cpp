#include "TamerSlimeLocomotion.h"

namespace
{
constexpr float MaxStepSeconds = 1.0f / 30.0f;
constexpr int32 MaxSubsteps = 8;

float FiniteNonNegative(float Value, float Fallback = 0.0f)
{
    return FMath::IsFinite(Value) ? FMath::Max(0.0f, Value) : Fallback;
}

float FinitePositive(float Value, float Fallback)
{
    return FMath::IsFinite(Value) ? FMath::Max(UE_KINDA_SMALL_NUMBER, Value) : Fallback;
}

void UpdatePose(const FTamerSlimeLocomotionConfig& Config, FTamerSlimeLocomotionState& State, FTamerSlimeLocomotionOutput& Output)
{
    const float Cycle = FMath::Fmod(State.StridePhase, 1.0f);
    if (State.Phase == ETamerSlimeLocomotionPhase::TurnCompression)
    {
        const float Alpha = FMath::Clamp(State.TurnElapsed / FMath::Max(Config.TurnCompressionDuration, UE_KINDA_SMALL_NUMBER), 0.0f, 1.0f);
        const float Compression = FMath::Sin(Alpha * UE_PI);
        Output.VerticalOffset = 0.0f;
        Output.VisualScale = FVector(1.0f + 0.15f * Compression, 1.0f + 0.15f * Compression, 1.0f - 0.25f * Compression);
        return;
    }
    if (Cycle < 0.28f)
    {
        State.Phase = ETamerSlimeLocomotionPhase::Contact;
        const float Compression = FMath::Sin((Cycle / 0.28f) * UE_PI);
        Output.VerticalOffset = 0.0f;
        Output.VisualScale = FVector(1.0f + 0.08f * Compression, 1.0f + 0.08f * Compression, 1.0f - 0.13f * Compression);
    }
    else if (Cycle < 0.42f)
    {
        State.Phase = ETamerSlimeLocomotionPhase::Launch;
        const float Alpha = (Cycle - 0.28f) / 0.14f;
        Output.VerticalOffset = 8.0f * Alpha;
        Output.VisualScale = FVector(0.94f, 0.94f, 1.12f);
    }
    else if (Cycle < 0.78f)
    {
        State.Phase = ETamerSlimeLocomotionPhase::Air;
        const float Alpha = (Cycle - 0.42f) / 0.36f;
        Output.VerticalOffset = 8.0f + FMath::Sin(Alpha * UE_PI) * 16.0f;
        Output.VisualScale = FVector(0.96f, 0.96f, 1.08f);
    }
    else
    {
        State.Phase = ETamerSlimeLocomotionPhase::Land;
        const float Alpha = (Cycle - 0.78f) / 0.22f;
        Output.VerticalOffset = FMath::Max(0.0f, 8.0f * (1.0f - Alpha));
        Output.VisualScale = FMath::Lerp(FVector(0.96f, 0.96f, 1.08f), FVector(1.08f, 1.08f, 0.86f), Alpha);
    }
}
}

FTamerSlimeLocomotionOutput FTamerSlimeLocomotion::Step(const FTamerSlimeLocomotionConfig& InConfig, FTamerSlimeLocomotionState& State, float DeltaSeconds, bool bSuppressTravel)
{
    FTamerSlimeLocomotionConfig Config = InConfig;
    Config.PatrolDistance = FiniteNonNegative(Config.PatrolDistance);
    Config.MaxSpeed = FiniteNonNegative(Config.MaxSpeed);
    Config.Acceleration = FiniteNonNegative(Config.Acceleration);
    Config.Deceleration = FinitePositive(Config.Deceleration, 1.0f);
    Config.TurnCompressionDuration = FinitePositive(Config.TurnCompressionDuration, 0.14f);
    Config.StrideLength = FinitePositive(Config.StrideLength, 85.0f);
    if (!FMath::IsFinite(State.Offset) || !FMath::IsFinite(State.Speed) || !FMath::IsFinite(State.StridePhase) || !FMath::IsFinite(State.TurnElapsed) || (State.Direction != -1 && State.Direction != 1))
    {
        State = FTamerSlimeLocomotionState{};
    }

    const float SafeDelta = FMath::IsFinite(DeltaSeconds) ? FMath::Clamp(DeltaSeconds, 0.0f, MaxStepSeconds * MaxSubsteps) : 0.0f;
    float Remaining = SafeDelta;
    while (Remaining > 0.0f)
    {
        const float StepSeconds = FMath::Min(Remaining, MaxStepSeconds);
        Remaining -= StepSeconds;
        if (State.Phase == ETamerSlimeLocomotionPhase::TurnCompression)
        {
            State.Speed = 0.0f;
            State.TurnElapsed += StepSeconds;
            if (State.TurnElapsed >= Config.TurnCompressionDuration)
            {
                State.Direction *= -1;
                State.TurnElapsed = 0.0f;
                State.Phase = ETamerSlimeLocomotionPhase::Contact;
            }
            continue;
        }
        if (bSuppressTravel)
        {
            State.Speed = FMath::Max(0.0f, State.Speed - Config.Deceleration * StepSeconds);
            continue;
        }
        const float RemainingDistance = FMath::Max(0.0f, Config.PatrolDistance - static_cast<float>(State.Direction) * State.Offset);
        const float TargetSpeed = FMath::Min(Config.MaxSpeed, FMath::Sqrt(2.0f * Config.Deceleration * RemainingDistance));
        const float Rate = State.Speed < TargetSpeed ? Config.Acceleration : Config.Deceleration;
        State.Speed = FMath::FInterpConstantTo(State.Speed, TargetSpeed, StepSeconds, Rate);
        const float Travel = FMath::Min(State.Speed * StepSeconds, RemainingDistance);
        State.Offset += static_cast<float>(State.Direction) * Travel;
        State.Offset = FMath::Clamp(State.Offset, -Config.PatrolDistance, Config.PatrolDistance);
        State.StridePhase = FMath::Fmod(State.StridePhase + Travel / Config.StrideLength, 1.0f);
        if (RemainingDistance <= 0.5f || FMath::IsNearlyEqual(static_cast<float>(State.Direction) * State.Offset, Config.PatrolDistance, 0.5f))
        {
            State.Offset = static_cast<float>(State.Direction) * Config.PatrolDistance;
            State.Speed = 0.0f;
            State.TurnElapsed = 0.0f;
            State.Phase = ETamerSlimeLocomotionPhase::TurnCompression;
        }
    }

    FTamerSlimeLocomotionOutput Output;
    Output.Offset = State.Offset;
    Output.Speed = State.Speed;
    Output.StridePhase = State.StridePhase;
    Output.Direction = State.Direction;
    Output.Phase = State.Phase;
    UpdatePose(Config, State, Output);
    Output.Phase = State.Phase;
    return Output;
}
