#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"
#include "Engine/GameInstance.h"
#include "TamerRunSubsystem.h"
#include "UObject/StrongObjectPtr.h"

namespace
{
bool HaveEqualRunSnapshot(const UTamerRunSubsystem& Left, const UTamerRunSubsystem& Right)
{
    const FTamerRunState LeftState = Left.GetRunState();
    const FTamerRunState RightState = Right.GetRunState();
    const TArray<FTamerRunMapNode> LeftNodes = Left.GetAllMapNodes();
    const TArray<FTamerRunMapNode> RightNodes = Right.GetAllMapNodes();
    if (LeftState.RunSeed != RightState.RunSeed
        || LeftState.Phase != RightState.Phase
        || LeftState.CurrentNodeId != RightState.CurrentNodeId
        || LeftState.ReachableNodeIds != RightState.ReachableNodeIds
        || LeftState.PendingEncounterMonsterIds != RightState.PendingEncounterMonsterIds
        || LeftState.Gold != RightState.Gold
        || LeftState.AugmentsOwned != RightState.AugmentsOwned
        || LeftNodes.Num() != RightNodes.Num())
    {
        return false;
    }

    for (int32 Index = 0; Index < LeftNodes.Num(); ++Index)
    {
        const FTamerRunMapNode& LeftNode = LeftNodes[Index];
        const FTamerRunMapNode& RightNode = RightNodes[Index];
        if (LeftNode.NodeId != RightNode.NodeId
            || !LeftNode.DisplayName.EqualTo(RightNode.DisplayName)
            || LeftNode.Depth != RightNode.Depth
            || LeftNode.NodeType != RightNode.NodeType
            || LeftNode.Element != RightNode.Element
            || LeftNode.ZoneId != RightNode.ZoneId
            || LeftNode.EventId != RightNode.EventId
            || LeftNode.OutgoingNodeIds != RightNode.OutgoingNodeIds
            || LeftNode.bResolved != RightNode.bResolved)
        {
            return false;
        }
    }
    return true;
}

bool HasExpectedInitialContract(const UTamerRunSubsystem& Run)
{
    const FTamerRunState State = Run.GetRunState();
    FTamerRunMapNode StartNode;
    return State.RunSeed == 1357
        && State.Phase == ETamerRunPhase::Combat
        && State.CurrentNodeId == TEXT("R1_D1_START")
        && State.ReachableNodeIds.IsEmpty()
        && State.PendingEncounterMonsterIds == TArray<FName>{TEXT("MON_01"), TEXT("MON_02"), TEXT("MON_04")}
        && State.Gold == 0
        && State.AugmentsOwned.IsEmpty()
        && Run.GetAllMapNodes().Num() == 9
        && Run.GetNode(TEXT("R1_D1_START"), StartNode)
        && StartNode.NodeType == ETamerRunNodeType::Start
        && StartNode.ZoneId == TEXT("ZONE_01")
        && StartNode.OutgoingNodeIds == TArray<FName>{TEXT("R1_D2_FIRE"), TEXT("R1_D2_WATER")}
        && !StartNode.bResolved;
}

bool HasExpectedPostStartContract(const UTamerRunSubsystem& Run)
{
    const FTamerRunState State = Run.GetRunState();
    FTamerRunMapNode StartNode;
    return State.RunSeed == 1357
        && State.Phase == ETamerRunPhase::Map
        && State.CurrentNodeId == TEXT("R1_D1_START")
        && State.ReachableNodeIds == TArray<FName>{TEXT("R1_D2_FIRE"), TEXT("R1_D2_WATER")}
        && State.PendingEncounterMonsterIds.IsEmpty()
        && Run.GetNode(TEXT("R1_D1_START"), StartNode)
        && StartNode.bResolved;
}

bool HasExpectedWaterContract(const UTamerRunSubsystem& Run)
{
    const FTamerRunState State = Run.GetRunState();
    return State.RunSeed == 1357
        && State.Phase == ETamerRunPhase::Combat
        && State.CurrentNodeId == TEXT("R1_D2_WATER")
        && State.ReachableNodeIds.IsEmpty()
        && State.PendingEncounterMonsterIds == TArray<FName>{TEXT("MON_05"), TEXT("MON_06")};
}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FTamerPrototypeDeterminismTest,
    "Tamer.Run.PrototypeDeterminism",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FTamerPrototypeDeterminismTest::RunTest(const FString& Parameters)
{
    // Strong owners protect two synchronous isolated models from GC. This is not a GameInstance lifecycle test.
    TStrongObjectPtr<UGameInstance> LeftOwner(NewObject<UGameInstance>());
    TStrongObjectPtr<UGameInstance> RightOwner(NewObject<UGameInstance>());
    TStrongObjectPtr<UTamerRunSubsystem> Left(NewObject<UTamerRunSubsystem>(LeftOwner.Get()));
    TStrongObjectPtr<UTamerRunSubsystem> Right(NewObject<UTamerRunSubsystem>(RightOwner.Get()));
    TestNotNull(TEXT("First isolated public-transition model is constructible"), Left.Get());
    TestNotNull(TEXT("Second isolated public-transition model is constructible"), Right.Get());
    if (!Left.IsValid() || !Right.IsValid())
    {
        return false;
    }

    Left->StartPrototypeRun(1357);
    Right->StartPrototypeRun(1357);
    TestTrue(TEXT("Left seed-1357 initial R1 contract is valid"), HasExpectedInitialContract(*Left));
    TestTrue(TEXT("Right seed-1357 initial R1 contract is valid"), HasExpectedInitialContract(*Right));
    TestTrue(TEXT("Seed 1357 creates identical isolated public snapshots"), HaveEqualRunSnapshot(*Left, *Right));

    const FTamerRunResolution LeftStart = Left->CompleteCurrentEncounter(true);
    const FTamerRunResolution RightStart = Right->CompleteCurrentEncounter(true);
    TestTrue(TEXT("Left start encounter transition succeeds"), LeftStart.bSucceeded);
    TestTrue(TEXT("Right start encounter transition succeeds"), RightStart.bSucceeded);
    TestTrue(TEXT("Left post-start route contract is valid"), HasExpectedPostStartContract(*Left));
    TestTrue(TEXT("Right post-start route contract is valid"), HasExpectedPostStartContract(*Right));
    TestTrue(TEXT("Seed 1357 remains identical after the same public transition"), HaveEqualRunSnapshot(*Left, *Right));

    const FTamerRunResolution LeftWater = Left->SelectReachableNode(TEXT("R1_D2_WATER"));
    const FTamerRunResolution RightWater = Right->SelectReachableNode(TEXT("R1_D2_WATER"));
    TestTrue(TEXT("Left Water route transition succeeds"), LeftWater.bSucceeded);
    TestTrue(TEXT("Right Water route transition succeeds"), RightWater.bSucceeded);
    TestTrue(TEXT("Left Water encounter contract is valid"), HasExpectedWaterContract(*Left));
    TestTrue(TEXT("Right Water encounter contract is valid"), HasExpectedWaterContract(*Right));
    TestTrue(TEXT("Seed 1357 remains identical after Water route selection"), HaveEqualRunSnapshot(*Left, *Right));

    return !HasAnyErrors();
}

#endif // WITH_DEV_AUTOMATION_TESTS

