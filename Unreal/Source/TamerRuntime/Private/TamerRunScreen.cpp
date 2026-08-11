#include "TamerRunScreen.h"

#include "Components/VerticalBox.h"
#include "Engine/GameInstance.h"
#include "Framework/Application/SlateApplication.h"
#include "TamerRunSubsystem.h"
#include "TamerPresentationStyle.h"
#include "Styling/CoreStyle.h"
#include "Styling/SlateTypes.h"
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
        SLATE_ARGUMENT(FTamerRouteLayout, Layout)
        SLATE_ARGUMENT(FLinearColor, CompletedEdgeColor)
        SLATE_ARGUMENT(FLinearColor, ReachableColor)
        SLATE_ARGUMENT(FLinearColor, LockedColor)
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs)
    {
        Nodes = InArgs._Nodes;
        State = InArgs._State;
        Layout = InArgs._Layout;
        CompletedEdgeColor = InArgs._CompletedEdgeColor;
        ReachableColor = InArgs._ReachableColor;
        LockedColor = InArgs._LockedColor;
    }

    virtual FVector2D ComputeDesiredSize(float) const override
    {
        return FVector2D(Layout.CanvasSize.X, Layout.CanvasSize.Y);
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
                const FVector2f* StartCenter = Layout.Centers.Find(From.NodeId);
                const FVector2f* EndCenter = Layout.Centers.Find(To.NodeId);
                if (!StartCenter || !EndCenter)
                {
                    continue;
                }
                FVector2f Start = *StartCenter;
                FVector2f End = *EndCenter;
                const FVector2f Direction = (End - Start).GetSafeNormal();
                Start += Direction * 42.0f;
                End -= Direction * 42.0f;
                const float Length = (End - Start).Length();
                const bool bCompleted = From.bResolved && To.bResolved;
                const bool bReachable = From.bResolved && State.ReachableNodeIds.Contains(To.NodeId);
                const FLinearColor Color = bCompleted
                    ? CompletedEdgeColor
                    : bReachable
                        ? ReachableColor
                        : LockedColor;
                const float Thickness = bCompleted ? 4.0f : (bReachable ? 5.0f : 1.25f);
                const float DashPitch = bReachable ? 16.0f : 26.0f;
                const float DashLength = bReachable ? 14.0f : 6.0f;
                const FLinearColor EdgeColor = bReachable
                    ? Color.CopyWithNewOpacity(1.0f)
                    : bCompleted ? Color : Color.CopyWithNewOpacity(Color.A * 0.45f);
                for (float Distance = 0.0f; Distance < Length; Distance += DashPitch)
                {
                    const float DashEnd = FMath::Min(Distance + DashLength, Length);
                    TArray<FVector2f> Dash = {
                        Start + Direction * Distance,
                        Start + Direction * DashEnd
                    };
                    FSlateDrawElement::MakeLines(OutDrawElements, LayerId,
                        AllottedGeometry.ToPaintGeometry(), Dash,
                        ESlateDrawEffect::None, EdgeColor, true, Thickness);
                }
            }
        }
        return LayerId;
    }

private:
    TArray<FTamerRunMapNode> Nodes;
    FTamerRunState State;
    FTamerRouteLayout Layout;
    FLinearColor CompletedEdgeColor;
    FLinearColor ReachableColor;
    FLinearColor LockedColor;
};
}

FTamerRouteLayout BuildTamerRouteLayout(const TArray<FTamerRunMapNode>& Nodes)
{
    constexpr float HorizontalPitch = 160.0f;
    constexpr float VerticalPitch = 105.0f;
    constexpr float HorizontalMargin = 90.0f;
    constexpr float VerticalMargin = 54.0f;

    TMap<int32, TArray<const FTamerRunMapNode*>> Rows;
    for (const FTamerRunMapNode& Node : Nodes)
    {
        Rows.FindOrAdd(Node.Depth).Add(&Node);
    }

    TArray<int32> Depths;
    Rows.GetKeys(Depths);
    Depths.Sort();
    TMap<FName, TArray<FName>> PredecessorIds;
    for (const FTamerRunMapNode& Node : Nodes)
    {
        for (const FName OutgoingNodeId : Node.OutgoingNodeIds)
        {
            PredecessorIds.FindOrAdd(OutgoingNodeId).Add(Node.NodeId);
        }
    }

    TMap<FName, float> OrderedPredecessorPositions;
    int32 MaxRowCount = 1;
    for (const int32 Depth : Depths)
    {
        TArray<const FTamerRunMapNode*>& Row = Rows.FindChecked(Depth);
        Row.Sort([&OrderedPredecessorPositions, &PredecessorIds](const FTamerRunMapNode& Left, const FTamerRunMapNode& Right)
        {
            const auto Barycenter = [&OrderedPredecessorPositions, &PredecessorIds](const FTamerRunMapNode& Node)
            {
                const TArray<FName>* Predecessors = PredecessorIds.Find(Node.NodeId);
                float Sum = 0.0f;
                int32 Count = 0;
                if (Predecessors)
                {
                    for (const FName PredecessorId : *Predecessors)
                    {
                        if (const float* Position = OrderedPredecessorPositions.Find(PredecessorId))
                        {
                            Sum += *Position;
                            ++Count;
                        }
                    }
                }
                return Count > 0 ? Sum / Count : -1.0f;
            };
            const float LeftBarycenter = Barycenter(Left);
            const float RightBarycenter = Barycenter(Right);
            if (!FMath::IsNearlyEqual(LeftBarycenter, RightBarycenter))
            {
                return LeftBarycenter < RightBarycenter;
            }
            return Left.NodeId.LexicalLess(Right.NodeId);
        });
        for (int32 NodeIndex = 0; NodeIndex < Row.Num(); ++NodeIndex)
        {
            OrderedPredecessorPositions.Add(Row[NodeIndex]->NodeId, static_cast<float>(NodeIndex));
        }
        MaxRowCount = FMath::Max(MaxRowCount, Row.Num());
    }

    FTamerRouteLayout Layout;
    Layout.CanvasSize.X = FMath::Max(1000.0f, HorizontalMargin * 2.0f + HorizontalPitch * FMath::Max(0, MaxRowCount - 1));
    Layout.CanvasSize.Y = FMath::Max(580.0f, VerticalMargin * 2.0f + VerticalPitch * FMath::Max(0, Depths.Num() - 1));
    for (int32 DepthIndex = 0; DepthIndex < Depths.Num(); ++DepthIndex)
    {
        const TArray<const FTamerRunMapNode*>& Row = Rows.FindChecked(Depths[DepthIndex]);
        const float RowWidth = HorizontalPitch * FMath::Max(0, Row.Num() - 1);
        const float StartX = (Layout.CanvasSize.X - RowWidth) * 0.5f;
        const float Y = Layout.CanvasSize.Y - VerticalMargin - VerticalPitch * DepthIndex;
        for (int32 NodeIndex = 0; NodeIndex < Row.Num(); ++NodeIndex)
        {
            Layout.Centers.Add(Row[NodeIndex]->NodeId, FVector2f(StartX + HorizontalPitch * NodeIndex, Y));
        }
    }
    return Layout;
}

TSharedRef<SWidget> UTamerRunScreen::RebuildWidget()
{
    return SAssignNew(RootBorder, SBorder)
        .Padding(FMargin(18.0f))
        .BorderImage(ResolveBrush(PresentationStyle ? &PresentationStyle->PanelBrush : nullptr))
        .BorderBackgroundColor(PresentationStyle ? PresentationStyle->PanelTint : FLinearColor(0.015f, 0.025f, 0.04f, 0.96f))
        .HAlign(HAlign_Center)
        .VAlign(VAlign_Fill)
        [
            SNew(SBox)
            .WidthOverride(1120.0f)
            [
                SNew(SVerticalBox)
                + SVerticalBox::Slot()
                .AutoHeight()
                .Padding(0.0f, 0.0f, 0.0f, 10.0f)
                [
                    SAssignNew(TitleText, STextBlock)
                    .Font(RunFont(PresentationStyle ? PresentationStyle->TitleFontSize : 30))
                    .ColorAndOpacity(PresentationStyle ? PresentationStyle->TitleColor : FLinearColor(0.78f, 0.94f, 1.0f, 1.0f))
                ]
                + SVerticalBox::Slot()
                .AutoHeight()
                .Padding(0.0f, 0.0f, 0.0f, 12.0f)
                [
                    SAssignNew(BodyText, STextBlock)
                    .Font(RunFont(PresentationStyle ? PresentationStyle->BodyFontSize : 18))
                    .ColorAndOpacity(PresentationStyle ? PresentationStyle->BodyColor : FLinearColor::White)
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

void UTamerRunScreen::SetPresentationStyle(const UTamerPresentationStyle* InStyle)
{
    PresentationStyle = const_cast<UTamerPresentationStyle*>(InStyle);
    ApplyPresentationStyle();
}

const FSlateBrush* UTamerRunScreen::ResolveBrush(const FSlateBrush* Candidate) const
{
    return Candidate && Candidate->DrawAs != ESlateBrushDrawType::NoDrawType
        ? Candidate
        : FCoreStyle::Get().GetBrush(TEXT("GenericWhiteBox"));
}

void UTamerRunScreen::ConfigureNodeButtonStyle(FButtonStyle& OutStyle, const FSlateBrush* Candidate) const
{
    OutStyle = FCoreStyle::Get().GetWidgetStyle<FButtonStyle>(TEXT("Button"));
    const FSlateBrush* Brush = ResolveBrush(Candidate);
    OutStyle.SetNormal(*Brush).SetHovered(*Brush).SetPressed(*Brush).SetDisabled(*Brush);
}

void UTamerRunScreen::ApplyPresentationStyle()
{
    if (RootBorder.IsValid())
    {
        RootBorder->SetBorderImage(ResolveBrush(PresentationStyle ? &PresentationStyle->PanelBrush : nullptr));
        RootBorder->SetBorderBackgroundColor(PresentationStyle ? PresentationStyle->PanelTint : FLinearColor(0.015f, 0.025f, 0.04f, 0.96f));
        RefreshFromRunState();
    }
}

void UTamerRunScreen::PlayUIFeedback(ETamerUIFeedback Cue)
{
    if (!PresentationStyle || !FSlateApplication::IsInitialized())
    {
        return;
    }

    switch (Cue)
    {
    case ETamerUIFeedback::Hover: FSlateApplication::Get().PlaySound(PresentationStyle->HoverSound); break;
    case ETamerUIFeedback::Confirm: FSlateApplication::Get().PlaySound(PresentationStyle->ConfirmSound); break;
    case ETamerUIFeedback::AcceptedRoute: FSlateApplication::Get().PlaySound(PresentationStyle->AcceptedRouteSound); break;
    }
}

void UTamerRunScreen::NativeConstruct()
{
    Super::NativeConstruct();
    RefreshFromRunState();
}

void UTamerRunScreen::NativeDestruct()
{
    Super::NativeDestruct();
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
    const FLinearColor ResolvedColor = PresentationStyle ? PresentationStyle->ResolvedColor : FLinearColor(0.10f, 0.085f, 0.065f, 0.98f);
    const FLinearColor CompletedEdgeColor = PresentationStyle ? PresentationStyle->CompletedEdgeColor : FLinearColor(0.95f, 0.76f, 0.10f, 1.0f);
    const FLinearColor ReachableColor = PresentationStyle ? PresentationStyle->ReachableColor : FLinearColor(0.94f, 0.84f, 0.62f, 1.0f);
    const FLinearColor LockedColor = PresentationStyle ? PresentationStyle->LockedColor : FLinearColor(0.24f, 0.21f, 0.17f, 0.58f);
    ConfigureNodeButtonStyle(ReachableNodeButtonStyle, PresentationStyle ? &PresentationStyle->ReachableNodeBrush : nullptr);
    ConfigureNodeButtonStyle(LockedNodeButtonStyle, PresentationStyle ? &PresentationStyle->LockedNodeBrush : nullptr);
    ConfigureNodeButtonStyle(ResolvedNodeButtonStyle, PresentationStyle ? &PresentationStyle->ResolvedNodeBrush : nullptr);
    ChoiceBox->ClearChildren();
    FocusableButtons.Reset();
    if (State.Phase == ETamerRunPhase::Map)
    {
        TitleText->SetText(FText::FromString(TEXT("원정 지도  ·  다음 루트를 선택하세요")));
        BodyText->SetText(FText::Format(
            FText::FromString(TEXT("Gold {0}  ·  증강 {1}개  ·  밝게 표시된 노드만 선택할 수 있습니다.")),
            FText::AsNumber(State.Gold),
            FText::AsNumber(State.AugmentsOwned.Num())));

        const TArray<FTamerRunMapNode> AllNodes = Run->GetAllMapNodes();
        const FTamerRouteLayout Layout = BuildTamerRouteLayout(AllNodes);
        TSharedRef<SConstraintCanvas> NodeCanvas = SNew(SConstraintCanvas);
        for (const FTamerRunMapNode& Node : AllNodes)
        {
            const bool bReachable = State.ReachableNodeIds.Contains(Node.NodeId);
            const FVector2f Position = Layout.Centers.FindChecked(Node.NodeId);
            const FLinearColor ElementColor = RouteElementColor(Node.Element);
            const FLinearColor TileColor = Node.bResolved
                ? ResolvedColor
                : bReachable
                    ? ReachableColor
                    : LockedColor;
            const FLinearColor TextColor = Node.bResolved
                ? FLinearColor(0.95f, 0.76f, 0.10f, 1.0f)
                : bReachable ? FLinearColor(0.08f, 0.07f, 0.05f, 1.0f)
                    : FLinearColor(0.50f, 0.45f, 0.37f, 1.0f);

            TSharedPtr<SButton> NodeButton;
            NodeCanvas->AddSlot()
                .Offset(FMargin(Position.X - 62.0f, Position.Y - 38.0f, 124.0f, 90.0f))
                .Anchors(FAnchors(0.0f, 0.0f))
                [
                    SAssignNew(NodeButton, SButton)
                    .IsEnabled(bReachable)
                    .ButtonStyle(Node.bResolved ? &ResolvedNodeButtonStyle : bReachable ? &ReachableNodeButtonStyle : &LockedNodeButtonStyle)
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
                            .Font(RunFont(16))
                            .ColorAndOpacity(TextColor)
                            .Justification(ETextJustify::Center)
                        ]
                    ]
                ];
            if (bReachable)
            {
                FocusableButtons.Add(NodeButton);
            }
        }

        ChoiceBox->AddSlot()
            .FillHeight(1.0f)
            [
                SNew(SScaleBox)
                .Stretch(EStretch::ScaleToFit)
                [
                    SNew(SBox)
                    .WidthOverride(Layout.CanvasSize.X)
                    .HeightOverride(Layout.CanvasSize.Y)
                    [
                        SNew(SBorder)
                        .Padding(0.0f)
                        .BorderBackgroundColor(FLinearColor(0.48f, 0.38f, 0.25f, 0.98f))
                        .BorderImage(ResolveBrush(PresentationStyle ? &PresentationStyle->NestedPanelBrush : nullptr))
                        [
                            SNew(SOverlay)
                            + SOverlay::Slot()
                            [
                                SNew(STamerRouteLines)
                                .Visibility(EVisibility::HitTestInvisible)
                                .Nodes(AllNodes)
                                .State(State)
                                .Layout(Layout)
                                .CompletedEdgeColor(CompletedEdgeColor)
                                .ReachableColor(ReachableColor)
                                .LockedColor(LockedColor)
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
            TSharedPtr<SButton> ChoiceButton;
            ChoiceBox->AddSlot()
                .AutoHeight()
                .Padding(0.0f, 6.0f)
                [
                    SAssignNew(ChoiceButton, SButton)
                    .ContentPadding(FMargin(20.0f, 12.0f))
                    .OnClicked_UObject(this, &UTamerRunScreen::HandleChoice, Index)
                    [
                        SNew(STextBlock)
                        .Text(Label)
                        .Font(RunFont(18))
                        .Justification(ETextJustify::Center)
                    ]
                ];
            FocusableButtons.Add(ChoiceButton);
        }
    }
    FocusFirstEnabledButton();
}

void UTamerRunScreen::FocusFirstEnabledButton()
{
    for (const TSharedPtr<SButton>& Button : FocusableButtons)
    {
        if (Button.IsValid() && Button->IsEnabled())
        {
            RootBorder->RegisterActiveTimer(0.0f, FWidgetActiveTimerDelegate::CreateLambda([Button](double, float)
            {
                FSlateApplication::Get().SetKeyboardFocus(Button.ToSharedRef(), EFocusCause::SetDirectly);
                FSlateApplication::Get().SetUserFocus(0, Button.ToSharedRef(), EFocusCause::SetDirectly);
                return EActiveTimerReturnType::Stop;
            }));
            break;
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
            if (Run->SelectReachableNode(Reachable[ChoiceIndex].NodeId).bSucceeded)
            {
                PlayUIFeedback(ETamerUIFeedback::Confirm);
            }
        }
    }
    else if (State.Phase == ETamerRunPhase::Event)
    {
        FTamerRunEventDefinition Event;
        if (Run->GetCurrentEvent(Event) && Event.Choices.IsValidIndex(ChoiceIndex))
        {
            if (Run->ResolveCurrentEvent(Event.Choices[ChoiceIndex].ChoiceId).bSucceeded)
            {
                PlayUIFeedback(ETamerUIFeedback::Confirm);
            }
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
        const FTamerRunResolution Resolution = Run->SelectReachableNode(NodeId);
        if (Resolution.bSucceeded)
        {
            PlayUIFeedback(ETamerUIFeedback::AcceptedRoute);
            RouteResolutionSummary = Resolution.Summary;
            RefreshFromRunState();
            if (Run->GetRunState().Phase == ETamerRunPhase::Map && BodyText.IsValid())
            {
                BodyText->SetText(RouteResolutionSummary);
            }
        }
    }
    return FReply::Handled();
}
