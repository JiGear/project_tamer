#include "TamerRunPrototypeAuditCommandlet.h"

#include "Engine/GameInstance.h"
#include "TamerRunScreen.h"
#include "TamerRunSubsystem.h"

namespace
{
bool Expect(bool bCondition, const TCHAR* Label)
{
    UE_LOG(LogTemp, Display, TEXT("TAMER_RUN_CHECK %s=%s"), Label, bCondition ? TEXT("true") : TEXT("false"));
    return bCondition;
}

bool CheckMonster(UTamerRunSubsystem* Run, FName MonsterId, ETamerElement Element, ETamerMonsterFunction Function)
{
    FTamerPrototypeMonster Monster;
    return Run->GetMonster(MonsterId, Monster)
        && Monster.MonsterId == MonsterId
        && Monster.Element == Element
        && Monster.Function == Function
        && Monster.BaseHP > 0
        && Monster.BaseAttack > 0;
}

bool SelectAndWin(UTamerRunSubsystem* Run, FName NodeId, int32 ExpectedMonsterCount)
{
    const FTamerRunResolution Selected = Run->SelectReachableNode(NodeId);
    const FTamerRunState InCombat = Run->GetRunState();
    if (!Selected.bSucceeded || InCombat.PendingEncounterMonsterIds.Num() != ExpectedMonsterCount)
    {
        return false;
    }
    return Run->CompleteCurrentEncounter(true).bSucceeded;
}

bool HasNoOverlappingCenters(const FTamerRouteLayout& Layout)
{
    constexpr float NodeWidth = 124.0f;
    constexpr float NodeHeight = 90.0f;
    TArray<FVector2f> Centers;
    Layout.Centers.GenerateValueArray(Centers);
    for (int32 Left = 0; Left < Centers.Num(); ++Left)
    {
        for (int32 Right = Left + 1; Right < Centers.Num(); ++Right)
        {
            if (FMath::Abs(Centers[Left].X - Centers[Right].X) < NodeWidth
                && FMath::Abs(Centers[Left].Y - Centers[Right].Y) < NodeHeight)
            {
                return false;
            }
        }
    }
    return true;
}

bool HasCentersWithinCanvas(const FTamerRouteLayout& Layout)
{
    constexpr float HalfNodeWidth = 62.0f;
    constexpr float NodeTopOffset = 38.0f;
    constexpr float NodeBottomOffset = 52.0f;
    for (const TPair<FName, FVector2f>& Pair : Layout.Centers)
    {
        if (Pair.Value.X - HalfNodeWidth < 0.0f || Pair.Value.X + HalfNodeWidth > Layout.CanvasSize.X
            || Pair.Value.Y - NodeTopOffset < 0.0f || Pair.Value.Y + NodeBottomOffset > Layout.CanvasSize.Y)
        {
            return false;
        }
    }
    return true;
}

bool HasExpectedRouteTopology(const TArray<FTamerRunMapNode>& Nodes)
{
    const TMap<FName, TArray<FName>> ExpectedOutgoing = {
        {TEXT("R1_D1_START"), {TEXT("R1_D2_FIRE"), TEXT("R1_D2_WATER")}},
        {TEXT("R1_D2_FIRE"), {TEXT("R1_D3_SHRINE"), TEXT("R1_D3_REST")}},
        {TEXT("R1_D2_WATER"), {TEXT("R1_D3_TREASURE"), TEXT("R1_D3_AUGMENT")}},
        {TEXT("R1_D3_SHRINE"), {TEXT("R1_D4_LORE")}},
        {TEXT("R1_D3_REST"), {TEXT("R1_D4_LORE")}},
        {TEXT("R1_D3_TREASURE"), {TEXT("R1_D4_LORE")}},
        {TEXT("R1_D3_AUGMENT"), {TEXT("R1_D4_LORE")}},
        {TEXT("R1_D4_LORE"), {TEXT("R1_D5_BOSS")}},
        {TEXT("R1_D5_BOSS"), {}}
    };
    if (Nodes.Num() != ExpectedOutgoing.Num())
    {
        return false;
    }
    for (const FTamerRunMapNode& Node : Nodes)
    {
        const TArray<FName>* Expected = ExpectedOutgoing.Find(Node.NodeId);
        if (!Expected || Node.OutgoingNodeIds != *Expected)
        {
            return false;
        }
    }
    return true;
}

float SignedTwiceTriangleArea(const FVector2f& Start, const FVector2f& End, const FVector2f& Point)
{
    return (End.X - Start.X) * (Point.Y - Start.Y)
        - (End.Y - Start.Y) * (Point.X - Start.X);
}

bool SegmentsCrossStrictly(
    const FVector2f& FirstStart,
    const FVector2f& FirstEnd,
    const FVector2f& SecondStart,
    const FVector2f& SecondEnd)
{
    const float FirstStartSide = SignedTwiceTriangleArea(SecondStart, SecondEnd, FirstStart);
    const float FirstEndSide = SignedTwiceTriangleArea(SecondStart, SecondEnd, FirstEnd);
    const float SecondStartSide = SignedTwiceTriangleArea(FirstStart, FirstEnd, SecondStart);
    const float SecondEndSide = SignedTwiceTriangleArea(FirstStart, FirstEnd, SecondEnd);
    return ((FirstStartSide > 0.0f && FirstEndSide < 0.0f) || (FirstStartSide < 0.0f && FirstEndSide > 0.0f))
        && ((SecondStartSide > 0.0f && SecondEndSide < 0.0f) || (SecondStartSide < 0.0f && SecondEndSide > 0.0f));
}

bool HasNoCrossingNonAdjacentRouteEdges(const TArray<FTamerRunMapNode>& Nodes, const FTamerRouteLayout& Layout)
{
    struct FRouteEdge
    {
        FName Start;
        FName End;
    };

    TArray<FRouteEdge> Edges;
    for (const FTamerRunMapNode& Node : Nodes)
    {
        if (!Layout.Centers.Contains(Node.NodeId))
        {
            return false;
        }
        for (const FName& OutgoingNodeId : Node.OutgoingNodeIds)
        {
            if (!Layout.Centers.Contains(OutgoingNodeId))
            {
                return false;
            }
            Edges.Add({Node.NodeId, OutgoingNodeId});
        }
    }

    for (int32 Left = 0; Left < Edges.Num(); ++Left)
    {
        for (int32 Right = Left + 1; Right < Edges.Num(); ++Right)
        {
            const FRouteEdge& First = Edges[Left];
            const FRouteEdge& Second = Edges[Right];
            if (First.Start == Second.Start || First.Start == Second.End
                || First.End == Second.Start || First.End == Second.End)
            {
                continue;
            }
            if (SegmentsCrossStrictly(
                Layout.Centers.FindChecked(First.Start),
                Layout.Centers.FindChecked(First.End),
                Layout.Centers.FindChecked(Second.Start),
                Layout.Centers.FindChecked(Second.End)))
            {
                return false;
            }
        }
    }
    return true;
}
}

UTamerRunPrototypeAuditCommandlet::UTamerRunPrototypeAuditCommandlet()
{
    IsClient = false;
    IsEditor = true;
    IsServer = false;
    LogToConsole = true;
}

int32 UTamerRunPrototypeAuditCommandlet::Main(const FString& Params)
{
    UGameInstance* GameInstance = NewObject<UGameInstance>();
    UTamerRunSubsystem* Run = NewObject<UTamerRunSubsystem>(GameInstance);
    Run->StartPrototypeRun(2468);

    const TArray<FTamerRunMapNode> InitialMap = Run->GetAllMapNodes();
    int32 EdgeCount = 0;
    bool bDeterministicOrder = InitialMap.Num() == 9;
    for (int32 Index = 0; Index < InitialMap.Num(); ++Index)
    {
        EdgeCount += InitialMap[Index].OutgoingNodeIds.Num();
        if (Index > 0)
        {
            const FTamerRunMapNode& Previous = InitialMap[Index - 1];
            const FTamerRunMapNode& Current = InitialMap[Index];
            bDeterministicOrder &= Previous.Depth < Current.Depth
                || (Previous.Depth == Current.Depth && Previous.NodeId.LexicalLess(Current.NodeId));
        }
    }

    bool bValid = Expect(
        InitialMap.Num() == 9 && EdgeCount == 11 && bDeterministicOrder,
        TEXT("RouteMapShape"));
    bValid &= Expect(HasExpectedRouteTopology(InitialMap), TEXT("RouteTopology"));
    const FTamerRouteLayout InitialLayout = BuildTamerRouteLayout(InitialMap);
    bValid &= Expect(
        InitialLayout.Centers.Num() == InitialMap.Num()
        && HasCentersWithinCanvas(InitialLayout),
        TEXT("DynamicLayout"));
    bValid &= Expect(HasNoOverlappingCenters(InitialLayout), TEXT("NoOverlap"));
    bValid &= Expect(
        HasNoCrossingNonAdjacentRouteEdges(InitialMap, InitialLayout),
        TEXT("RouteEdgesDoNotCross"));

    TArray<FTamerRunMapNode> SyntheticNodes;
    const TArray<TPair<FName, int32>> SyntheticDefinitions = {
        {TEXT("NEW_Z"), -10}, {TEXT("NEW_A"), 7}, {TEXT("NEW_Q"), 7}, {TEXT("NEW_M"), 1000}
    };
    for (const TPair<FName, int32>& Definition : SyntheticDefinitions)
    {
        FTamerRunMapNode Node;
        Node.NodeId = Definition.Key;
        Node.Depth = Definition.Value;
        SyntheticNodes.Add(Node);
    }
    const FTamerRouteLayout SyntheticLayout = BuildTamerRouteLayout(SyntheticNodes);
    const FTamerRouteLayout RepeatedSyntheticLayout = BuildTamerRouteLayout(SyntheticNodes);
    bool bSparseLayoutStable = SyntheticLayout.Centers.Num() == SyntheticNodes.Num()
        && HasCentersWithinCanvas(SyntheticLayout)
        && HasNoOverlappingCenters(SyntheticLayout)
        && SyntheticLayout.CanvasSize == RepeatedSyntheticLayout.CanvasSize;
    for (const FTamerRunMapNode& Node : SyntheticNodes)
    {
        bSparseLayoutStable &= SyntheticLayout.Centers.FindRef(Node.NodeId) == RepeatedSyntheticLayout.Centers.FindRef(Node.NodeId);
    }
    bValid &= Expect(bSparseLayoutStable, TEXT("NewIdsAndSparseDepths"));
    bValid &= Expect(
        Run->GetRunState().CurrentNodeId == TEXT("R1_D1_START")
        && Run->GetRunState().Phase == ETamerRunPhase::Combat
        && Run->GetRunState().PendingEncounterMonsterIds.Num() == 3,
        TEXT("StartEncounterReady"));
    bValid &= Expect(
        Run->GetMonsterCatalogSize() == 30
        &&
        CheckMonster(Run, TEXT("MON_01"), ETamerElement::Grass, ETamerMonsterFunction::Vanguard)
        && CheckMonster(Run, TEXT("MON_04"), ETamerElement::Grass, ETamerMonsterFunction::Ranger)
        && CheckMonster(Run, TEXT("MON_07"), ETamerElement::Fire, ETamerMonsterFunction::Striker)
        && CheckMonster(Run, TEXT("MON_05"), ETamerElement::Water, ETamerMonsterFunction::Ranger)
        && CheckMonster(Run, TEXT("MON_TOTO"), ETamerElement::Grass, ETamerMonsterFunction::Vanguard),
        TEXT("MonsterDiversity"));

    bValid &= Expect(Run->CompleteCurrentEncounter(true).bSucceeded, TEXT("StartEncounter"));
    bValid &= Expect(Run->GetRunState().ReachableNodeIds.Num() == 2, TEXT("ElementBranch"));
    bValid &= Expect(SelectAndWin(Run, TEXT("R1_D2_WATER"), 2), TEXT("WaterEncounter"));

    const FTamerRunResolution TreasureSelected = Run->SelectReachableNode(TEXT("R1_D3_TREASURE"));
    FTamerRunEventDefinition Treasure;
    bValid &= Expect(
        TreasureSelected.bSucceeded
        && Run->GetCurrentEvent(Treasure)
        && Treasure.EventId == TEXT("EVENT_TREASURE")
        && Treasure.Choices.Num() == 2,
        TEXT("TreasureEvent"));
    const FTamerRunResolution TreasureResolved = Run->ResolveCurrentEvent(TEXT("TREASURE_SAFE"));
    bValid &= Expect(TreasureResolved.bSucceeded && Run->GetRunState().Gold == 60, TEXT("TreasureChoice"));

    const FTamerRunResolution LoreSelected = Run->SelectReachableNode(TEXT("R1_D4_LORE"));
    FTamerRunEventDefinition Lore;
    bValid &= Expect(
        LoreSelected.bSucceeded
        && Run->GetCurrentEvent(Lore)
        && Lore.EventId == TEXT("EVENT_TOTO_LORE"),
        TEXT("TotoLoreEvent"));
    bValid &= Expect(Run->ResolveCurrentEvent(TEXT("LORE_INVESTIGATE")).bSucceeded, TEXT("TotoLoreChoice"));
    bValid &= Expect(SelectAndWin(Run, TEXT("R1_D5_BOSS"), 1), TEXT("BossEncounter"));
    bValid &= Expect(Run->GetRunState().Phase == ETamerRunPhase::Complete, TEXT("RunComplete"));

    Run->StartPrototypeRun(8642);
    bValid &= Expect(Run->CompleteCurrentEncounter(true).bSucceeded, TEXT("FireStartEncounter"));
    bValid &= Expect(SelectAndWin(Run, TEXT("R1_D2_FIRE"), 3), TEXT("FireEncounter"));
    bValid &= Expect(Run->SelectReachableNode(TEXT("R1_D3_SHRINE")).bSucceeded, TEXT("ShrineEvent"));
    const FTamerRunResolution ShrineResolved = Run->ResolveCurrentEvent(TEXT("SHRINE_POWER"));
    bValid &= Expect(
        ShrineResolved.bSucceeded
        && Run->GetRunState().AugmentsOwned.Contains(TEXT("AUG_GLUTTONY_01")),
        TEXT("ShrinePowerChoice"));
    bValid &= Expect(Run->SelectReachableNode(TEXT("R1_D4_LORE")).bSucceeded, TEXT("FireTotoLore"));
    bValid &= Expect(Run->ResolveCurrentEvent(TEXT("LORE_ADVANCE")).bSucceeded, TEXT("FireLoreAdvance"));
    bValid &= Expect(SelectAndWin(Run, TEXT("R1_D5_BOSS"), 1), TEXT("FireBossEncounter"));

    Run->StartPrototypeRun(9753);
    Run->CompleteCurrentEncounter(true);
    SelectAndWin(Run, TEXT("R1_D2_FIRE"), 3);
    const FTamerRunResolution RestResolved = Run->SelectReachableNode(TEXT("R1_D3_REST"));
    bValid &= Expect(
        RestResolved.bSucceeded
        && RestResolved.bPartyRestored
        && RestResolved.Summary.ToString() == TEXT("야영지에서 파티가 회복했습니다.")
        && Run->GetRunState().Phase == ETamerRunPhase::Map
        && Run->GetRunState().ReachableNodeIds == TArray<FName>{TEXT("R1_D4_LORE")},
        TEXT("RestRoute"));

    Run->StartPrototypeRun(1357);
    Run->CompleteCurrentEncounter(true);
    SelectAndWin(Run, TEXT("R1_D2_WATER"), 2);
    const FTamerRunResolution AugmentResolved = Run->SelectReachableNode(TEXT("R1_D3_AUGMENT"));
    bValid &= Expect(
        AugmentResolved.bSucceeded
        && AugmentResolved.GrantedAugment == TEXT("AUG_WRATH_01")
        && Run->GetRunState().ReachableNodeIds.Contains(TEXT("R1_D4_LORE")),
        TEXT("AugmentRoute"));

    UE_LOG(LogTemp, Display,
        TEXT("TAMER_RUN_PROTOTYPE_SUMMARY Valid=%s Seed=%d Gold=%d Route=Water/Treasure/Lore MonsterCatalog=%d"),
        bValid ? TEXT("true") : TEXT("false"),
        Run->GetRunState().RunSeed,
        Run->GetRunState().Gold,
        Run->GetMonsterCatalogSize());
    return bValid ? 0 : 1;
}
