#include "TamerRunSubsystem.h"

#include "Engine/GameInstance.h"
#include "Engine/DataTable.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "TamerRunScreen.h"
#include "TamerPresentationStyle.h"
#include "UObject/UObjectGlobals.h"

namespace TamerRun
{
FTamerPrototypeMonster MakeMonster(
    const TCHAR* Id,
    const TCHAR* DisplayName,
    ETamerElement Element,
    ETamerMonsterFunction Function,
    int32 HP,
    int32 Attack,
    float Range,
    float Speed)
{
    FTamerPrototypeMonster Monster;
    Monster.MonsterId = FName(Id);
    Monster.DisplayName = FText::FromString(DisplayName);
    Monster.Element = Element;
    Monster.Function = Function;
    Monster.BaseHP = HP;
    Monster.BaseAttack = Attack;
    Monster.AttackRange = Range;
    Monster.MoveSpeed = Speed;
    return Monster;
}

FTamerRunMapNode MakeNode(
    const TCHAR* Id,
    const TCHAR* DisplayName,
    int32 Depth,
    ETamerRunNodeType Type,
    ETamerElement Element,
    const TCHAR* ZoneId,
    const TCHAR* EventId,
    std::initializer_list<const TCHAR*> Outgoing)
{
    FTamerRunMapNode Node;
    Node.NodeId = FName(Id);
    Node.DisplayName = FText::FromString(DisplayName);
    Node.Depth = Depth;
    Node.NodeType = Type;
    Node.Element = Element;
    Node.ZoneId = FName(ZoneId);
    Node.EventId = FName(EventId);
    for (const TCHAR* OutgoingId : Outgoing)
    {
        Node.OutgoingNodeIds.Add(FName(OutgoingId));
    }
    return Node;
}

FTamerRunEventChoice MakeChoice(const TCHAR* Id, const TCHAR* Label, const TCHAR* Preview)
{
    FTamerRunEventChoice Choice;
    Choice.ChoiceId = FName(Id);
    Choice.Label = FText::FromString(Label);
    Choice.Preview = FText::FromString(Preview);
    return Choice;
}
}

const FSoftObjectPath& UTamerRunSubsystem::GetDefaultPresentationStylePath()
{
    static const FSoftObjectPath Path(
        TEXT("/Game/Tamer/Presentation/UI/DA_Q01_PresentationStyle.DA_Q01_PresentationStyle"));
    return Path;
}

void UTamerRunSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    if (PresentationStyleAsset.IsNull())
    {
        PresentationStyleAsset = TSoftObjectPtr<UTamerPresentationStyle>(GetDefaultPresentationStylePath());
    }
    WorldCleanupHandle = FWorldDelegates::OnWorldCleanup.AddUObject(this, &UTamerRunSubsystem::HandleWorldCleanup);
    PostLoadMapHandle = FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &UTamerRunSubsystem::HandlePostLoadMap);
    BuildPrototypeCatalog();
    BuildPrototypeEvents();
    StartPrototypeRun(1337);
}

void UTamerRunSubsystem::Deinitialize()
{
    DismissRunScreen(true);
    if (WorldCleanupHandle.IsValid())
    {
        FWorldDelegates::OnWorldCleanup.Remove(WorldCleanupHandle);
        WorldCleanupHandle.Reset();
    }
    if (PostLoadMapHandle.IsValid())
    {
        FCoreUObjectDelegates::PostLoadMapWithWorld.Remove(PostLoadMapHandle);
        PostLoadMapHandle.Reset();
    }
    OnRunStateChanged.Clear();
    Nodes.Reset();
    Monsters.Reset();
    Events.Reset();
    ZoneMonsterIds.Reset();
    RunState = FTamerRunState();
    CurrentEncounterAssignmentIndex = 0;
    Super::Deinitialize();
}

void UTamerRunSubsystem::StartPrototypeRun(int32 RequestedSeed)
{
    if (Monsters.IsEmpty())
    {
        BuildPrototypeCatalog();
    }
    if (Events.IsEmpty())
    {
        BuildPrototypeEvents();
    }
    BuildPrototypeMap();
    RunState = FTamerRunState();
    RunState.RunSeed = RequestedSeed == 0 ? 1337 : RequestedSeed;
    RunState.Phase = ETamerRunPhase::Combat;
    RunState.CurrentNodeId = TEXT("R1_D1_START");
    RunState.PendingEncounterMonsterIds = ZoneMonsterIds.FindRef(TEXT("ZONE_01"));
    CurrentEncounterAssignmentIndex = 0;
    BroadcastState();
}

TArray<FTamerRunMapNode> UTamerRunSubsystem::GetReachableNodes() const
{
    TArray<FTamerRunMapNode> Result;
    for (const FName NodeId : RunState.ReachableNodeIds)
    {
        if (const FTamerRunMapNode* Node = Nodes.Find(NodeId))
        {
            Result.Add(*Node);
        }
    }
    Result.Sort([](const FTamerRunMapNode& Left, const FTamerRunMapNode& Right)
    {
        return Left.NodeId.LexicalLess(Right.NodeId);
    });
    return Result;
}

TArray<FTamerRunMapNode> UTamerRunSubsystem::GetAllMapNodes() const
{
    TArray<FTamerRunMapNode> Result;
    Nodes.GenerateValueArray(Result);
    Result.Sort([](const FTamerRunMapNode& Left, const FTamerRunMapNode& Right)
    {
        return Left.Depth == Right.Depth
            ? Left.NodeId.LexicalLess(Right.NodeId)
            : Left.Depth < Right.Depth;
    });
    return Result;
}

bool UTamerRunSubsystem::GetNode(FName NodeId, FTamerRunMapNode& OutNode) const
{
    if (const FTamerRunMapNode* Node = Nodes.Find(NodeId))
    {
        OutNode = *Node;
        return true;
    }
    return false;
}

bool UTamerRunSubsystem::GetMonster(FName MonsterId, FTamerPrototypeMonster& OutMonster) const
{
    if (const FTamerPrototypeMonster* Monster = Monsters.Find(MonsterId))
    {
        OutMonster = *Monster;
        return true;
    }
    return false;
}

bool UTamerRunSubsystem::GetCurrentEvent(FTamerRunEventDefinition& OutEvent) const
{
    const FTamerRunMapNode* Node = Nodes.Find(RunState.CurrentNodeId);
    if (!Node || RunState.Phase != ETamerRunPhase::Event)
    {
        return false;
    }
    if (const FTamerRunEventDefinition* Event = Events.Find(Node->EventId))
    {
        OutEvent = *Event;
        return true;
    }
    return false;
}

FTamerRunResolution UTamerRunSubsystem::SelectReachableNode(FName NodeId)
{
    FTamerRunResolution Resolution;
    if (RunState.Phase != ETamerRunPhase::Map || !RunState.ReachableNodeIds.Contains(NodeId))
    {
        Resolution.Summary = FText::FromString(TEXT("선택할 수 없는 루트입니다."));
        return Resolution;
    }

    FTamerRunMapNode* Node = Nodes.Find(NodeId);
    if (!Node || Node->bResolved)
    {
        Resolution.Summary = FText::FromString(TEXT("이미 해결했거나 존재하지 않는 노드입니다."));
        return Resolution;
    }

    RunState.CurrentNodeId = NodeId;
    RunState.ReachableNodeIds.Reset();
    RunState.PendingEncounterMonsterIds.Reset();
    Resolution.bSucceeded = true;

    switch (Node->NodeType)
    {
    case ETamerRunNodeType::Start:
    case ETamerRunNodeType::Battle:
    case ETamerRunNodeType::Elite:
    case ETamerRunNodeType::Boss:
        RunState.Phase = Node->NodeType == ETamerRunNodeType::Boss
            ? ETamerRunPhase::Boss
            : ETamerRunPhase::Combat;
        if (const TArray<FName>* Encounter = ZoneMonsterIds.Find(Node->ZoneId))
        {
            RunState.PendingEncounterMonsterIds = *Encounter;
        }
        CurrentEncounterAssignmentIndex = 0;
        Resolution.Summary = FText::Format(
            FText::FromString(TEXT("{0} 조우가 시작됩니다. 몬스터 {1}종")),
            Node->DisplayName,
            FText::AsNumber(RunState.PendingEncounterMonsterIds.Num()));
        break;
    case ETamerRunNodeType::Event:
        RunState.Phase = ETamerRunPhase::Event;
        Resolution.Summary = FText::FromString(TEXT("이벤트 선택지가 열렸습니다."));
        break;
    case ETamerRunNodeType::Rest:
        RunState.Phase = ETamerRunPhase::Rest;
        Resolution.bPartyRestored = true;
        Resolution.Summary = FText::FromString(TEXT("야영지에서 파티가 회복했습니다."));
        ResolveNodeAndAdvance();
        break;
    case ETamerRunNodeType::Augment:
        RunState.Phase = ETamerRunPhase::Augment;
        Resolution.GrantedAugment = TEXT("AUG_WRATH_01");
        RunState.AugmentsOwned.AddUnique(Resolution.GrantedAugment);
        Resolution.Summary = FText::FromString(TEXT("분노 증강을 획득했습니다."));
        ResolveNodeAndAdvance();
        break;
    }

    BroadcastState();
    return Resolution;
}

FTamerRunResolution UTamerRunSubsystem::ResolveCurrentEvent(FName ChoiceId)
{
    FTamerRunResolution Resolution;
    FTamerRunEventDefinition Event;
    if (!GetCurrentEvent(Event) || !Event.Choices.ContainsByPredicate(
        [ChoiceId](const FTamerRunEventChoice& Choice) { return Choice.ChoiceId == ChoiceId; }))
    {
        Resolution.Summary = FText::FromString(TEXT("현재 이벤트에 없는 선택지입니다."));
        return Resolution;
    }

    Resolution.bSucceeded = true;
    if (ChoiceId == TEXT("TREASURE_SAFE"))
    {
        Resolution.GoldDelta = 60;
        Resolution.Summary = FText::FromString(TEXT("안전하게 상자를 열어 60 Gold를 얻었습니다."));
    }
    else if (ChoiceId == TEXT("TREASURE_RISK"))
    {
        Resolution.GoldDelta = 100;
        Resolution.Summary = FText::FromString(TEXT("봉인을 깨고 100 Gold를 얻었습니다. 불길한 기척이 남습니다."));
    }
    else if (ChoiceId == TEXT("SHRINE_REST"))
    {
        Resolution.bPartyRestored = true;
        Resolution.Summary = FText::FromString(TEXT("숲의 제단에서 파티가 회복했습니다."));
    }
    else if (ChoiceId == TEXT("SHRINE_POWER"))
    {
        Resolution.GrantedAugment = TEXT("AUG_GLUTTONY_01");
        RunState.AugmentsOwned.AddUnique(Resolution.GrantedAugment);
        Resolution.Summary = FText::FromString(TEXT("대가를 약속하고 탐식 증강을 얻었습니다."));
    }
    else if (ChoiceId == TEXT("LORE_INVESTIGATE"))
    {
        Resolution.Summary = FText::FromString(TEXT("부러진 뿔과 뼛조각에서 토토가 영역을 지키는 이유를 읽었습니다."));
    }
    else
    {
        Resolution.Summary = FText::FromString(TEXT("흔적을 따라 토토의 굴로 향합니다."));
    }

    RunState.Gold += Resolution.GoldDelta;
    ResolveNodeAndAdvance();
    BroadcastState();
    return Resolution;
}

FTamerRunResolution UTamerRunSubsystem::CompleteCurrentEncounter(bool bVictory)
{
    FTamerRunResolution Resolution;
    if (RunState.Phase != ETamerRunPhase::Combat && RunState.Phase != ETamerRunPhase::Boss)
    {
        Resolution.Summary = FText::FromString(TEXT("진행 중인 전투가 없습니다."));
        return Resolution;
    }
    if (!bVictory)
    {
        RunState.Phase = ETamerRunPhase::Complete;
        RunState.PendingEncounterMonsterIds.Reset();
        Resolution.bSucceeded = true;
        Resolution.Summary = FText::FromString(TEXT("원정이 종료되었습니다."));
        BroadcastState();
        return Resolution;
    }

    Resolution.bSucceeded = true;
    Resolution.Summary = FText::FromString(
        RunState.Phase == ETamerRunPhase::Boss
            ? TEXT("토토를 쓰러뜨리고 첫 원정을 완료했습니다.")
            : TEXT("조우를 해결했습니다. 다음 루트를 선택하세요."));
    ResolveNodeAndAdvance();
    BroadcastState();
    return Resolution;
}

FName UTamerRunSubsystem::ClaimNextEncounterMonsterId()
{
    if (RunState.PendingEncounterMonsterIds.IsEmpty()
        || (RunState.Phase != ETamerRunPhase::Combat && RunState.Phase != ETamerRunPhase::Boss))
    {
        return NAME_None;
    }
    const int32 Index = CurrentEncounterAssignmentIndex++ % RunState.PendingEncounterMonsterIds.Num();
    return RunState.PendingEncounterMonsterIds[Index];
}

void UTamerRunSubsystem::BuildPrototypeCatalog()
{
    using namespace TamerRun;
    Monsters.Reset();
    ZoneMonsterIds.Reset();

    if (const UDataTable* MonsterTable = LoadObject<UDataTable>(
        nullptr,
        TEXT("/Game/Tamer/Run/Data/DT_R1MonsterNative.DT_R1MonsterNative")))
    {
        for (const TPair<FName, uint8*>& Pair : MonsterTable->GetRowMap())
        {
            FTamerPrototypeMonster Monster = *reinterpret_cast<const FTamerPrototypeMonster*>(Pair.Value);
            Monster.MonsterId = Pair.Key;
            Monsters.Add(Pair.Key, Monster);
        }
    }
    if (const UDataTable* ZoneTable = LoadObject<UDataTable>(
        nullptr,
        TEXT("/Game/Tamer/Run/Data/DT_R1ZoneNative.DT_R1ZoneNative")))
    {
        for (const TPair<FName, uint8*>& Pair : ZoneTable->GetRowMap())
        {
            const FTamerPrototypeZone& Zone = *reinterpret_cast<const FTamerPrototypeZone*>(Pair.Value);
            TArray<FName>& MonsterIds = ZoneMonsterIds.Add(Pair.Key);
            TArray<FString> Tokens;
            Zone.MonsterSet.ParseIntoArray(Tokens, TEXT(","), true);
            for (FString& Token : Tokens)
            {
                Token.TrimStartAndEndInline();
                MonsterIds.Add(FName(Token));
            }
            if (!Zone.BossRow.IsNone())
            {
                MonsterIds.AddUnique(Zone.BossRow);
            }
        }
    }

    if (!Monsters.IsEmpty() && !ZoneMonsterIds.IsEmpty())
    {
        return;
    }

    Monsters.Reset();
    ZoneMonsterIds.Reset();
    const TArray<FTamerPrototypeMonster> Definitions = {
        MakeMonster(TEXT("MON_01"), TEXT("새싹 다람쥐"), ETamerElement::Grass, ETamerMonsterFunction::Vanguard, 130, 14, 150, 480),
        MakeMonster(TEXT("MON_02"), TEXT("이끼 달팽이"), ETamerElement::Grass, ETamerMonsterFunction::Debuffer, 150, 10, 150, 400),
        MakeMonster(TEXT("MON_04"), TEXT("씨앗 참새"), ETamerElement::Grass, ETamerMonsterFunction::Ranger, 80, 13, 450, 650),
        MakeMonster(TEXT("MON_07"), TEXT("불씨 여우"), ETamerElement::Fire, ETamerMonsterFunction::Striker, 90, 16, 150, 620),
        MakeMonster(TEXT("MON_08"), TEXT("잿불 도롱뇽"), ETamerElement::Fire, ETamerMonsterFunction::Striker, 110, 15, 150, 540),
        MakeMonster(TEXT("MON_09"), TEXT("불티 나방"), ETamerElement::Fire, ETamerMonsterFunction::Debuffer, 85, 13, 150, 640),
        MakeMonster(TEXT("MON_05"), TEXT("물방울 개구리"), ETamerElement::Water, ETamerMonsterFunction::Ranger, 95, 14, 150, 600),
        MakeMonster(TEXT("MON_06"), TEXT("서리 게"), ETamerElement::Water, ETamerMonsterFunction::Vanguard, 120, 12, 150, 500),
        MakeMonster(TEXT("MON_TOTO"), TEXT("뼈 수집가 토토"), ETamerElement::Grass, ETamerMonsterFunction::Vanguard, 820, 50, 180, 620)
    };
    for (const FTamerPrototypeMonster& Monster : Definitions)
    {
        Monsters.Add(Monster.MonsterId, Monster);
    }

    ZoneMonsterIds = {
        {TEXT("ZONE_01"), {TEXT("MON_01"), TEXT("MON_02"), TEXT("MON_04")}},
        {TEXT("ZONE_02"), {TEXT("MON_07"), TEXT("MON_08"), TEXT("MON_09")}},
        {TEXT("ZONE_03"), {TEXT("MON_05"), TEXT("MON_06")}},
        {TEXT("ZONE_05"), {TEXT("MON_TOTO")}}
    };
}

void UTamerRunSubsystem::BuildPrototypeMap()
{
    using namespace TamerRun;
    Nodes.Reset();
    const TArray<FTamerRunMapNode> Definitions = {
        MakeNode(TEXT("R1_D1_START"), TEXT("풀숲 초입"), 1, ETamerRunNodeType::Start, ETamerElement::Grass, TEXT("ZONE_01"), TEXT(""), {TEXT("R1_D2_FIRE"), TEXT("R1_D2_WATER")}),
        MakeNode(TEXT("R1_D2_FIRE"), TEXT("잿불 오솔길"), 2, ETamerRunNodeType::Battle, ETamerElement::Fire, TEXT("ZONE_02"), TEXT(""), {TEXT("R1_D3_SHRINE"), TEXT("R1_D3_REST")}),
        MakeNode(TEXT("R1_D2_WATER"), TEXT("젖은 굴"), 2, ETamerRunNodeType::Battle, ETamerElement::Water, TEXT("ZONE_03"), TEXT(""), {TEXT("R1_D3_TREASURE"), TEXT("R1_D3_AUGMENT")}),
        MakeNode(TEXT("R1_D3_SHRINE"), TEXT("숲의 제단"), 3, ETamerRunNodeType::Event, ETamerElement::Grass, TEXT(""), TEXT("EVENT_SHRINE"), {TEXT("R1_D4_LORE")}),
        MakeNode(TEXT("R1_D3_REST"), TEXT("안전한 야영지"), 3, ETamerRunNodeType::Rest, ETamerElement::Neutral, TEXT(""), TEXT(""), {TEXT("R1_D4_LORE")}),
        MakeNode(TEXT("R1_D3_TREASURE"), TEXT("침수된 보물고"), 3, ETamerRunNodeType::Event, ETamerElement::Water, TEXT(""), TEXT("EVENT_TREASURE"), {TEXT("R1_D4_LORE")}),
        MakeNode(TEXT("R1_D3_AUGMENT"), TEXT("탐식의 샘"), 3, ETamerRunNodeType::Augment, ETamerElement::Water, TEXT(""), TEXT(""), {TEXT("R1_D4_LORE")}),
        MakeNode(TEXT("R1_D4_LORE"), TEXT("토토의 흔적"), 4, ETamerRunNodeType::Event, ETamerElement::Grass, TEXT(""), TEXT("EVENT_TOTO_LORE"), {TEXT("R1_D5_BOSS")}),
        MakeNode(TEXT("R1_D5_BOSS"), TEXT("토토의 굴"), 5, ETamerRunNodeType::Boss, ETamerElement::Grass, TEXT("ZONE_05"), TEXT(""), {})
    };
    for (const FTamerRunMapNode& Node : Definitions)
    {
        Nodes.Add(Node.NodeId, Node);
    }
}

void UTamerRunSubsystem::BuildPrototypeEvents()
{
    using namespace TamerRun;
    Events.Reset();

    FTamerRunEventDefinition Treasure;
    Treasure.EventId = TEXT("EVENT_TREASURE");
    Treasure.Title = FText::FromString(TEXT("침수된 보물고"));
    Treasure.Body = FText::FromString(TEXT("물에 잠긴 상자에 오래된 봉인이 남아 있습니다."));
    Treasure.Choices = {
        MakeChoice(TEXT("TREASURE_SAFE"), TEXT("조심스럽게 연다"), TEXT("Gold +60")),
        MakeChoice(TEXT("TREASURE_RISK"), TEXT("봉인을 깨뜨린다"), TEXT("Gold +100, 위험의 흔적"))
    };
    Events.Add(Treasure.EventId, Treasure);

    FTamerRunEventDefinition Shrine;
    Shrine.EventId = TEXT("EVENT_SHRINE");
    Shrine.Title = FText::FromString(TEXT("숲의 제단"));
    Shrine.Body = FText::FromString(TEXT("덩굴 사이의 제단이 따뜻한 빛과 굶주린 속삭임을 함께 내보냅니다."));
    Shrine.Choices = {
        MakeChoice(TEXT("SHRINE_REST"), TEXT("회복을 청한다"), TEXT("파티 회복")),
        MakeChoice(TEXT("SHRINE_POWER"), TEXT("힘을 받아들인다"), TEXT("탐식 증강 획득"))
    };
    Events.Add(Shrine.EventId, Shrine);

    FTamerRunEventDefinition Lore;
    Lore.EventId = TEXT("EVENT_TOTO_LORE");
    Lore.Title = FText::FromString(TEXT("토토의 흔적"));
    Lore.Body = FText::FromString(TEXT("부러진 뿔과 가지런히 놓인 뼛조각이 굴 입구로 이어집니다."));
    Lore.Choices = {
        MakeChoice(TEXT("LORE_INVESTIGATE"), TEXT("흔적을 조사한다"), TEXT("토토의 사연 확인")),
        MakeChoice(TEXT("LORE_ADVANCE"), TEXT("굴로 향한다"), TEXT("보스 루트 개방"))
    };
    Events.Add(Lore.EventId, Lore);
}

void UTamerRunSubsystem::ResolveNodeAndAdvance()
{
    FTamerRunMapNode* Node = Nodes.Find(RunState.CurrentNodeId);
    if (!Node)
    {
        return;
    }
    Node->bResolved = true;
    RunState.PendingEncounterMonsterIds.Reset();
    RunState.ReachableNodeIds = Node->OutgoingNodeIds;
    RunState.Phase = RunState.ReachableNodeIds.IsEmpty()
        ? ETamerRunPhase::Complete
        : ETamerRunPhase::Map;
}

void UTamerRunSubsystem::BroadcastState()
{
    OnRunStateChanged.Broadcast(RunState);
    RefreshRunScreen();
}

void UTamerRunSubsystem::RefreshRunScreen()
{
    UWorld* World = GetWorld();
    if (!World || !World->IsGameWorld())
    {
        return;
    }
    APlayerController* PlayerController = UGameplayStatics::GetPlayerController(World, 0);
    if (!PlayerController)
    {
        return;
    }

    const bool bNeedsChoice = RunState.Phase == ETamerRunPhase::Map
        || RunState.Phase == ETamerRunPhase::Event;
    if (bNeedsChoice)
    {
        bool bCreatedThisCall = false;
        if (!IsValid(RunScreen))
        {
            RunScreen = CreateWidget<UTamerRunScreen>(PlayerController, UTamerRunScreen::StaticClass());
            if (RunScreen)
            {
                RunScreen->SetPresentationStyle(PresentationStyleAsset.LoadSynchronous());
                RunScreen->AddToViewport(100);
                bCreatedThisCall = true;
            }
        }
        if (RunScreen && !bCreatedThisCall)
        {
            RunScreen->RefreshFromRunState();
        }
        if (RunScreen && !InputOwner.IsValid())
        {
            const bool bForeignUiLikelyOwnsInput = PlayerController->IsPaused()
                || PlayerController->bShowMouseCursor;
            InputOwner = PlayerController;
            bOwnedPause = !PlayerController->IsPaused() && PlayerController->SetPause(true);
            bOwnedCursor = !PlayerController->bShowMouseCursor;
            if (bOwnedCursor)
            {
                PlayerController->bShowMouseCursor = true;
            }

            if (!bForeignUiLikelyOwnsInput)
            {
                // Only a known gameplay-owned controller is normalized back to GameOnly.
                // A pre-existing paused/cursor UI keeps its foreign input-mode ownership.
                FInputModeGameAndUI InputMode;
                InputMode.SetWidgetToFocus(RunScreen->TakeWidget());
                InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
                InputMode.SetHideCursorDuringCapture(false);
                PlayerController->SetInputMode(InputMode);
                bOwnedInputMode = true;
            }
        }
    }
    else
    {
        DismissRunScreen(true);
    }
}

void UTamerRunSubsystem::DismissRunScreen(bool bRestoreOwnedInput)
{
    if (IsValid(RunScreen))
    {
        RunScreen->RemoveFromParent();
    }
    RunScreen = nullptr;
    if (bRestoreOwnedInput && InputOwner.IsValid())
    {
        if (bOwnedInputMode)
        {
            InputOwner->SetInputMode(FInputModeGameOnly());
        }
        if (bOwnedPause && InputOwner->IsPaused())
        {
            InputOwner->SetPause(false);
        }
        if (bOwnedCursor)
        {
            InputOwner->bShowMouseCursor = false;
        }
    }
    InputOwner.Reset();
    bOwnedPause = false;
    bOwnedCursor = false;
    bOwnedInputMode = false;
}

void UTamerRunSubsystem::HandleWorldCleanup(UWorld* World, bool bSessionEnded, bool bCleanupResources)
{
    if (World && World == GetWorld())
    {
        DismissRunScreen(false);
    }
}

void UTamerRunSubsystem::HandlePostLoadMap(UWorld* LoadedWorld)
{
    if (LoadedWorld && LoadedWorld == GetWorld() && LoadedWorld->IsGameWorld())
    {
        RefreshRunScreen();
    }
}
