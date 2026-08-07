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
    const FTamerRouteLayout InitialLayout = BuildTamerRouteLayout(InitialMap);
    bValid &= Expect(
        InitialLayout.Centers.Num() == InitialMap.Num()
        && HasCentersWithinCanvas(InitialLayout),
        TEXT("DynamicLayout"));
    bValid &= Expect(HasNoOverlappingCenters(InitialLayout), TEXT("NoOverlap"));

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
        && Run->GetRunState().ReachableNodeIds.Contains(TEXT("R1_D4_LORE")),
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
