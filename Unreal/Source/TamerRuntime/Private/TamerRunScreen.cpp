#include "TamerRunScreen.h"

#include "Components/VerticalBox.h"
#include "Engine/GameInstance.h"
#include "TamerRunSubsystem.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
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
}

TSharedRef<SWidget> UTamerRunScreen::RebuildWidget()
{
    return SAssignNew(RootBorder, SBorder)
        .Padding(FMargin(36.0f))
        .BorderBackgroundColor(FLinearColor(0.015f, 0.025f, 0.04f, 0.96f))
        .HAlign(HAlign_Center)
        .VAlign(VAlign_Center)
        [
            SNew(SBox)
            .WidthOverride(720.0f)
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
                .AutoHeight()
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
        TitleText->SetText(FText::FromString(TEXT("다음 루트를 선택하세요")));
        BodyText->SetText(FText::Format(
            FText::FromString(TEXT("현재 Gold {0}  ·  선택한 증강 {1}개\n노드의 속성과 유형은 진입 전에 공개됩니다.")),
            FText::AsNumber(State.Gold),
            FText::AsNumber(State.AugmentsOwned.Num())));
        const TArray<FTamerRunMapNode> Reachable = Run->GetReachableNodes();
        for (int32 Index = 0; Index < Reachable.Num(); ++Index)
        {
            const FTamerRunMapNode& Node = Reachable[Index];
            const FText Label = FText::Format(
                FText::FromString(TEXT("{0}  [{1}]")),
                Node.DisplayName,
                NodeTypeLabel(Node.NodeType));
            ChoiceBox->AddSlot()
                .AutoHeight()
                .Padding(0.0f, 6.0f)
                [
                    SNew(SButton)
                    .ContentPadding(FMargin(20.0f, 14.0f))
                    .OnClicked_UObject(this, &UTamerRunScreen::HandleChoice, Index)
                    [
                        SNew(STextBlock)
                        .Text(Label)
                        .Font(RunFont(20))
                        .Justification(ETextJustify::Center)
                    ]
                ];
        }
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
