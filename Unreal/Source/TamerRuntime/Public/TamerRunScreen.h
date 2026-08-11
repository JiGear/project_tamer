#pragma once

#include "Blueprint/UserWidget.h"
#include "Styling/SlateTypes.h"
#include "TamerRunTypes.h"
#include "TamerRunScreen.generated.h"

class SBorder;
class STextBlock;
class SVerticalBox;
class SButton;
class UTamerPresentationStyle;
struct FSlateBrush;

enum class ETamerUIFeedback : uint8
{
    Hover,
    Confirm,
    AcceptedRoute
};

struct FTamerRouteLayout
{
    FVector2f CanvasSize = FVector2f(1000.0f, 580.0f);
    TMap<FName, FVector2f> Centers;
};

TAMERRUNTIME_API FTamerRouteLayout BuildTamerRouteLayout(const TArray<FTamerRunMapNode>& Nodes);

UCLASS()
class TAMERRUNTIME_API UTamerRunScreen final : public UUserWidget
{
    GENERATED_BODY()

public:
    void SetPresentationStyle(const UTamerPresentationStyle* InStyle);
    void ApplyPresentationStyle();
    void PlayUIFeedback(ETamerUIFeedback Cue);
    void RefreshFromRunState();

protected:
    virtual TSharedRef<SWidget> RebuildWidget() override;
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;

private:
    void FocusFirstEnabledButton();
    const FSlateBrush* ResolveBrush(const FSlateBrush* Candidate) const;
    void ConfigureNodeButtonStyle(FButtonStyle& OutStyle, const FSlateBrush* Candidate) const;

    FReply HandleChoice(int32 ChoiceIndex);
    FReply HandleRouteNode(FName NodeId);

    TSharedPtr<SBorder> RootBorder;
    TSharedPtr<STextBlock> TitleText;
    TSharedPtr<STextBlock> BodyText;
    TSharedPtr<SVerticalBox> ChoiceBox;
    TArray<TSharedPtr<SButton>> FocusableButtons;
    FText RouteResolutionSummary;
    UPROPERTY(Transient)
    TObjectPtr<UTamerPresentationStyle> PresentationStyle;
    FButtonStyle ReachableNodeButtonStyle;
    FButtonStyle LockedNodeButtonStyle;
    FButtonStyle ResolvedNodeButtonStyle;
};
