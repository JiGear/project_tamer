#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"
#include "TamerSlimeLocomotion.h"

#include <limits>

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FTamerSlimeGroundedLocomotionTest,
    "Tamer.Presentation.SlimeGroundedLocomotion",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FTamerSlimeGroundedLocomotionTest::RunTest(const FString& Parameters)
{
    FTamerSlimeLocomotionConfig Config;
    Config.PatrolDistance = 100.0f;
    Config.MaxSpeed = 80.0f;
    Config.Acceleration = 160.0f;
    Config.Deceleration = 240.0f;
    Config.TurnCompressionDuration = 0.12f;
    Config.StrideLength = 40.0f;

    FTamerSlimeLocomotionState State;
    const FTamerSlimeLocomotionOutput First = FTamerSlimeLocomotion::Step(Config, State, 0.1f);
    TestTrue(TEXT("Patrol accelerates instead of starting at constant speed"), First.Speed > 0.0f && First.Speed < Config.MaxSpeed);
    TestTrue(TEXT("Stride phase advances from actual distance"), First.StridePhase > 0.0f);

    const float PhaseBeforePause = State.StridePhase;
    const float OffsetBeforePause = State.Offset;
    const FTamerSlimeLocomotionOutput Paused = FTamerSlimeLocomotion::Step(Config, State, 0.1f, true);
    TestEqual(TEXT("No travel does not advance stride phase"), Paused.StridePhase, PhaseBeforePause);
    TestEqual(TEXT("Attack travel suppression holds patrol offset"), Paused.Offset, OffsetBeforePause);

    FTamerSlimeLocomotionConfig DistanceConfig = Config;
    DistanceConfig.Acceleration = 1000.0f;
    DistanceConfig.Deceleration = 1000.0f;
    DistanceConfig.MaxSpeed = 20.0f;
    DistanceConfig.StrideLength = 40.0f;
    FTamerSlimeLocomotionState DistanceState;
    const FTamerSlimeLocomotionOutput DistanceStep = FTamerSlimeLocomotion::Step(DistanceConfig, DistanceState, 0.1f);
    TestTrue(TEXT("Stride phase equals actual travel divided by stride length"),
        FMath::IsNearlyEqual(DistanceStep.StridePhase, DistanceStep.Offset / DistanceConfig.StrideLength, UE_KINDA_SMALL_NUMBER));

    FTamerSlimeLocomotionConfig NonFiniteConfig = Config;
    NonFiniteConfig.MaxSpeed = std::numeric_limits<float>::quiet_NaN();
    NonFiniteConfig.Acceleration = std::numeric_limits<float>::infinity();
    NonFiniteConfig.StrideLength = std::numeric_limits<float>::quiet_NaN();
    FTamerSlimeLocomotionState NonFiniteState;
    const FTamerSlimeLocomotionOutput NonFinite = FTamerSlimeLocomotion::Step(NonFiniteConfig, NonFiniteState, 0.1f);
    TestTrue(TEXT("Non-finite tuning is sanitized before locomotion math"),
        FMath::IsFinite(NonFinite.Offset) && FMath::IsFinite(NonFinite.Speed)
        && FMath::IsFinite(NonFinite.StridePhase) && FMath::IsFinite(NonFinite.VerticalOffset)
        && !NonFinite.VisualScale.ContainsNaN());

    State.Offset = Config.PatrolDistance - 0.25f;
    State.Speed = 5.0f;
    State.Direction = 1;
    const FTamerSlimeLocomotionOutput Endpoint = FTamerSlimeLocomotion::Step(Config, State, 0.1f);
    TestTrue(TEXT("Endpoint enters grounded turn compression"), Endpoint.Phase == ETamerSlimeLocomotionPhase::TurnCompression);
    TestTrue(TEXT("Endpoint does not instantly reverse direction"), Endpoint.Direction == 1 && FMath::IsNearlyZero(Endpoint.Speed));

    const FTamerSlimeLocomotionOutput Turning = FTamerSlimeLocomotion::Step(Config, State, 0.05f);
    TestTrue(TEXT("Turn compression keeps contact with the floor"), Turning.VerticalOffset == 0.0f && Turning.Direction == 1);
    const FTamerSlimeLocomotionOutput Reversed = FTamerSlimeLocomotion::Step(Config, State, 0.2f);
    TestTrue(TEXT("Direction changes only after turn compression"), Reversed.Direction == -1);

    const FTamerSlimeLocomotionOutput LargeStep = FTamerSlimeLocomotion::Step(Config, State, 10.0f);
    TestTrue(TEXT("Large DeltaSeconds remains finite"), FMath::IsFinite(LargeStep.Offset) && FMath::IsFinite(LargeStep.Speed) && FMath::IsFinite(LargeStep.StridePhase));
    TestTrue(TEXT("Large DeltaSeconds cannot teleport beyond patrol bounds"), FMath::Abs(LargeStep.Offset) <= Config.PatrolDistance);

    return !HasAnyErrors();
}

#endif // WITH_DEV_AUTOMATION_TESTS
