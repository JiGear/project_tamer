#include "TamerRunScreen.h"

#include "Components/VerticalBox.h"
#include "Engine/GameInstance.h"
#include "TamerRunSubsystem.h"
#include "Styling/CoreStyle.h"
#include "Rendering/DrawElements.h"
#include "Widgets/SLeafWidget.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SConstraintCanvas.h"
#include "Widgets/Layout/SScaleBox.h"
#include "Widgets/SOverlay.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

namespace
{
FText NodeTypeLabel(ETamerRunNodeType NodeType)
{
    switch (NodeType)
    {
    case ETamerRunNodeType::Start: return FText::FromString(TEXT("시작"));
    case ETamerRunNodeType::Battle: return FText::FromString(TEXT("전투"));
    case ETamerRunNodeType::Elite: return FText::FromString(TEXT("엘리트"));
    case ETamerRunNodeType::Event: return FText::FromString(TEXT("이벤트"));
    case ETamerRunNodeType::Rest: return FText::FromString(TEXT("휴식"));
    case ETamerRunNodeType::Augment: return FText::FromString(TEXT("증강"));
    case ETamerRunNodeType::Boss: return FText::FromString(TEXT("보스"));
    }
    return FText::GetEmpty();
}

FSlateFontInfo RunFont(int32 Size)
{
    return FCoreStyle::GetDefaultFontStyle(TEXT("Regular"), Size);
}

FVector2f RouteNodePosition(FName NodeId)
{
    static const TMap<FName, FVector2f> Positions = {
        {TEXT("R1_D1_START"), FVector2f(500.0f, 610.0f)},
        {TEXT("R1_D2_FIRE"), FVector2f(300.0f, 470.0f)},
        {TEXT("R1_D2_WATER"), FVector2f(700.0f, 470.0f)},
        {TEXT("R1_D3_SHRINE"), FVector2f(120.0f, 320.0f)},
        {TEXT("R1_D3_REST"), FVector2f(370.0f, 320.0f)},
        {TEXT("R1_D3_TREASURE"), FVector2f(630.0f, 320.0f)},
        {TEXT("R1_D3_AUGMENT"), FVector2f(880.0f, 320.0f)},
        {TEXT("R1_D4_LORE"), FVector2f(500.0f, 175.0f)},
        {TEXT("R1_D5_BOSS"), FVector2f(500.0f, 45.0f)}
    };
    if (const FVector2f* Position = Positions.Find(NodeId))
    {
        return *Position;
    }
    return FVector2f(500.0f, 610.0f);
}

FLinearColor RouteElementColor(ETamerElement Element)
{
    switch (Element)
    {
    case ETamerElement::Grass: return FLinearColor(0.20f, 0.52f, 0.20f, 1.0f);
    case ETamerElement::Fire: return FLinearColor(0.78f, 0.20f, 0.10f, 1.0f);
    case ETamerElement::Water: return FLinearColor(0.10f, 0.42f, 0.72f, 1.0f);
    default: return FLinearColor(0.55f, 0.50f, 0.42f, 1.0f);
    }
}

FText RouteIcon(ETamerRunNodeType NodeType)
{
    switch (NodeType)
    {
    case ETamerRunNodeType::Start: return FText::FromString(TEXT("●"));
    case ETamerRunNodeType::Battle: return FText::FromString(TEXT("⚔"));
    case ETamerRunNodeType::Elite: return FText::FromString(TEXT("◆"));
    case ETamerRunNodeType::Event: return FText::FromString(TEXT("?"));
    case ETamerRunNodeType::Rest: return FText::FromString(TEXT("Zz"));
    case ETamerRunNodeType::Augment: return FText::FromString(TEXT("+"));
    case ETamerRunNodeType::Boss: return FText::FromString(TEXT("♛"));
    }
    return FText::FromString(TEXT("?"));
}

class STamerRouteLines final : public SLeafWidget
{
public:
    SLATE_BEGIN_ARGS(STamerRouteLines) {}
        SLATE_ARGUMENT(TArray<FTamerRunMapNode>, Nodes)
        SLATE_ARGUMENT(FTamerRunState, State)
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs)
    {
        Nodes = InArgs._Nodes;
        State = InArgs._State;
    }

    virtual FVector2D ComputeDesiredSize(float) const override
    {
        return FVector2D(1000.0f, 660.0f);
    }

    virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry,
        const FSlateRect& CullingRect, FSlateWindowElementList& OutDrawElements,
        int32 LayerId, const FWidgetStyle& WidgetStyle, bool bParentEnabled) const override
    {
        TMap<FName, const FTamerRunMapNode*> ById;
        for (const FTamerRunMapNode& Node : Nodes)
        {
            ById.Add(Node.NodeId, &Node);
        }

        for (const FTamerRunMapNode& From : Nodes)
        {
            for (const FName ToId : From.OutgoingNodeIds)
            {
                const FTamerRunMapNode* const* FoundTo = ById.Find(ToId);
                if (!FoundTo)
                {
                    continue;
                }
                const FTamerRunMapNode& To = **FoundTo;
                FVector2f Start = RouteNodePosition(From.NodeId);
                FVector2f End = RouteNodePosition(To.NodeId);
                const FVector2f Direction = (End - Start).GetSafeNormal();
                Start += Direction * 42.0f;
                End -= Direction * 42.0f;
                const float Length = (End - Start).Length();
                const bool bCompleted = From.bResolved && To.bResolved;
                const bool bReachable = From.bResolved && State.ReachableNodeIds.Contains(To.NodeId);
                const FLinearColor Color = bCompleted
                    ? FLinearColor(0.95f, 0.76f, 0.10f, 1.0f)
                    : bReachable
                        ? FLinearColor(1.0f, 0.90f, 0.28f, 0.95f)
                        : FLinearColor(0.25f, 0.21f, 0.16f, 0.42f);
                const float Thickness = bCompleted ? 4.0f : (bReachable ? 3.0f : 2.0f);
                for (float Distance = 0.0f; Distance < Length; Distance += 18.0f)
                {
                    const float DashEnd = FMath::Min(Distance + 10.0f, Length);
                    TArray<FVector2f> Dash = {
                        Start + Direction * Distance,
                        Start + Direction * DashEnd
                    };
                    FSlateDrawElement::MakeLines(OutDrawElements, LayerId,
                        AllottedGeometry.ToPaintGeometry(), Dash,
                        ESlateDrawEffect::None, Color, true, Thickness);
                }
            }
        }
        return LayerId;
    }

private:
    TArray<FTamerRunMapNode> Nodes;
    FTamerRunState State;
};
}

TSharedRef<SWidget> UTamerRunScreen::RebuildWidget()
{
    return SAssignNew(RootBorder, SBorder)
        .Padding(FMargin(36.0f))
        .BorderBackgroundColor(FLinearColor(0.015f, 0.025f, 0.04f, 0.96f))
        .HAlign(HAlign_Center)
        .VAlign(VAlign_Fill)
        [
            SNew(SBox)
            .WidthOverride(1120.0f)
            [
                SNew(SVerticalBox)
                + SVerticalBox::Slot()
                .AutoHeight()
                .Padding(0.0f, 0.0f, 0.0f, 14.0f)
                [
                    SAssignNew(TitleText, STextBlock)
                    .Font(RunFont(30))
                    .ColorAndOpacity(FLinearColor(0.78f, 0.94f, 1.0f, 1.0f))
                ]
                + SVerticalBox::Slot()
                .AutoHeight()
                .Padding(0.0f, 0.0f, 0.0f, 22.0f)
                [
                    SAssignNew(BodyText, STextBlock)
                    .Font(RunFont(18))
                    .ColorAndOpacity(FLinearColor::White)
                    .AutoWrapText(true)
                ]
                + SVerticalBox::Slot()
                .FillHeight(1.0f)
                [
                    SAssignNew(ChoiceBox, SVerticalBox)
                ]
            ]
        ];
}

void UTamerRunScreen::NativeConstruct()
{
    Super::NativeConstruct();
    if (UGameInstance* GameInstance = GetGameInstance())
    {
        if (UTamerRunSubsystem* Run = GameInstance->GetSubsystem<UTamerRunSubsystem>())
        {
            Run->OnRunStateChanged.AddUniqueDynamic(this, &UTamerRunScreen::HandleRunStateChanged);
        }
    }
    RefreshFromRunState();
}

void UTamerRunScreen::NativeDestruct()
{
    if (UGameInstance* GameInstance = GetGameInstance())
    {
        if (UTamerRunSubsystem* Run = GameInstance->GetSubsystem<UTamerRunSubsystem>())
        {
            Run->OnRunStateChanged.RemoveDynamic(this, &UTamerRunScreen::HandleRunStateChanged);
        }
    }
    Super::NativeDestruct();
}

void UTamerRunScreen::HandleRunStateChanged(const FTamerRunState& State)
{
    RefreshFromRunState();
}

void UTamerRunScreen::RefreshFromRunState()
{
    if (!TitleText.IsValid() || !BodyText.IsValid() || !ChoiceBox.IsValid())
    {
        return;
    }
    UGameInstance* GameInstance = GetGameInstance();
    UTamerRunSubsystem* Run = GameInstance ? GameInstance->GetSubsystem<UTamerRunSubsystem>() : nullptr;
    if (!Run)
    {
        return;
    }

    const FTamerRunState State = Run->GetRunState();
    ChoiceBox->ClearChildren();
    if (State.Phase == ETamerRunPhase::Map)
    {
        TitleText->SetText(FText::FromString(TEXT("원정 지도  ·  다음 루트를 선택하세요")));
        BodyText->SetText(FText::Format(
            FText::FromString(TEXT("Gold {0}  ·  증강 {1}개  ·  밝게 표시된 노드만 선택할 수 있습니다.")),
            FText::AsNumber(State.Gold),
            FText::AsNumber(State.AugmentsOwned.Num())));

        const TArray<FTamerRunMapNode> AllNodes = Run->GetAllMapNodes();
        TSharedRef<SConstraintCanvas> NodeCanvas = SNew(SConstraintCanvas);
        for (const FTamerRunMapNode& Node : AllNodes)
        {
            const bool bReachable = State.ReachableNodeIds.Contains(Node.NodeId);
            const FVector2f Position = RouteNodePosition(Node.NodeId);
            const FLinearColor ElementColor = RouteElementColor(Node.Element);
            const FLinearColor TileColor = Node.bResolved
                ? FLinearColor(0.10f, 0.085f, 0.065f, 0.98f)
                : bReachable
                    ? FLinearColor(0.94f, 0.84f, 0.62f, 1.0f)
                    : FLinearColor(0.24f, 0.21f, 0.17f, 0.58f);
            const FLinearColor TextColor = Node.bResolved
                ? FLinearColor(0.95f, 0.76f, 0.10f, 1.0f)
                : bReachable ? FLinearColor(0.08f, 0.07f, 0.05f, 1.0f)
                    : FLinearColor(0.50f, 0.45f, 0.37f, 1.0f);

            NodeCanvas->AddSlot()
                .Offset(FMargin(Position.X - 62.0f, Position.Y - 38.0f, 124.0f, 90.0f))
                .Anchors(FAnchors(0.0f, 0.0f))
                [
                    SNew(SButton)
                    .IsEnabled(bReachable)
                    .ButtonColorAndOpacity(TileColor)
                    .ForegroundColor(TextColor)
                    .ContentPadding(FMargin(8.0f, 5.0f))
                    .OnClicked_UObject(this, &UTamerRunScreen::HandleRouteNode, Node.NodeId)
                    [
                        SNew(SVerticalBox)
                        + SVerticalBox::Slot()
                        .AutoHeight()
                        .HAlign(HAlign_Center)
                        [
                            SNew(STextBlock)
                            .Text(Node.bResolved ? FText::FromString(TEXT("✓")) : RouteIcon(Node.NodeType))
                            .Font(RunFont(25))
                            .ColorAndOpacity(bReachable ? ElementColor : TextColor)
                        ]
                        + SVerticalBox::Slot()
                        .AutoHeight()
                        .HAlign(HAlign_Center)
                        [
                            SNew(STextBlock)
                            .Text(Node.DisplayName)
                            .Font(RunFont(13))
                            .ColorAndOpacity(TextColor)
                            .Justification(ETextJustify::Center)
                        ]
                    ]
                ];
        }

        ChoiceBox->AddSlot()
            .FillHeight(1.0f)
            [
                SNew(SScaleBox)
                .Stretch(EStretch::ScaleToFit)
                [
                    SNew(SBox)
                    .WidthOverride(1000.0f)
                    .HeightOverride(660.0f)
                    [
                        SNew(SBorder)
                        .Padding(0.0f)
                        .BorderBackgroundColor(FLinearColor(0.48f, 0.38f, 0.25f, 0.98f))
                        [
                            SNew(SOverlay)
                            + SOverlay::Slot()
                            [
                                SNew(STamerRouteLines)
                                .Nodes(AllNodes)
                                .State(State)
                            ]
                            + SOverlay::Slot()
                            [
                                NodeCanvas
                            ]
                        ]
                    ]
                ]
            ];
    }
    else if (State.Phase == ETamerRunPhase::Event)
    {
        FTamerRunEventDefinition Event;
        if (!Run->GetCurrentEvent(Event))
        {
            return;
        }
        TitleText->SetText(Event.Title);
        BodyText->SetText(Event.Body);
        for (int32 Index = 0; Index < Event.Choices.Num(); ++Index)
        {
            const FTamerRunEventChoice& Choice = Event.Choices[Index];
            const FText Label = FText::Format(
                FText::FromString(TEXT("{0}\n{1}")),
                Choice.Label,
                Choice.Preview);
            ChoiceBox->AddSlot()
                .AutoHeight()
                .Padding(0.0f, 6.0f)
                [
                    SNew(SButton)
                    .ContentPadding(FMargin(20.0f, 12.0f))
                    .OnClicked_UObject(this, &UTamerRunScreen::HandleChoice, Index)
                    [
                        SNew(STextBlock)
                        .Text(Label)
                        .Font(RunFont(18))
                        .Justification(ETextJustify::Center)
                    ]
                ];
        }
    }
}

FReply UTamerRunScreen::HandleChoice(int32 ChoiceIndex)
{
    UGameInstance* GameInstance = GetGameInstance();
    UTamerRunSubsystem* Run = GameInstance ? GameInstance->GetSubsystem<UTamerRunSubsystem>() : nullptr;
    if (!Run)
    {
        return FReply::Handled();
    }
    const FTamerRunState State = Run->GetRunState();
    if (State.Phase == ETamerRunPhase::Map)
    {
        const TArray<FTamerRunMapNode> Reachable = Run->GetReachableNodes();
        if (Reachable.IsValidIndex(ChoiceIndex))
        {
            Run->SelectReachableNode(Reachable[ChoiceIndex].NodeId);
        }
    }
    else if (State.Phase == ETamerRunPhase::Event)
    {
        FTamerRunEventDefinition Event;
        if (Run->GetCurrentEvent(Event) && Event.Choices.IsValidIndex(ChoiceIndex))
        {
            Run->ResolveCurrentEvent(Event.Choices[ChoiceIndex].ChoiceId);
        }
    }
    return FReply::Handled();
}

FReply UTamerRunScreen::HandleRouteNode(FName NodeId)
{
    UGameInstance* GameInstance = GetGameInstance();
    UTamerRunSubsystem* Run = GameInstance ? GameInstance->GetSubsystem<UTamerRunSubsystem>() : nullptr;
    if (Run)
    {
        Run->SelectReachableNode(NodeId);
    }
    return FReply::Handled();
}
