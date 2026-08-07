#pragma once

#include "Blueprint/UserWidget.h"
#include "TamerRunTypes.h"
#include "TamerRunScreen.generated.h"

class SBorder;
class STextBlock;
class SVerticalBox;
class SButton;

struct FTamerRouteLayout
{
    FVector2f CanvasSize = FVector2f(1000.0f, 660.0f);
    TMap<FName, FVector2f> Centers;
};

TAMERRUNTIME_API FTamerRouteLayout BuildTamerRouteLayout(const TArray<FTamerRunMapNode>& Nodes);

UCLASS()
class TAMERRUNTIME_API UTamerRunScreen final : public UUserWidget
{
    GENERATED_BODY()

public:
    void RefreshFromRunState();

protected:
    virtual TSharedRef<SWidget> RebuildWidget() override;
    virtual void NativeConstruct() override;
    virtual void NativeDestruct() override;

private:
    void FocusFirstEnabledButton();

    FReply HandleChoice(int32 ChoiceIndex);
    FReply HandleRouteNode(FName NodeId);

    TSharedPtr<SBorder> RootBorder;
    TSharedPtr<STextBlock> TitleText;
    TSharedPtr<STextBlock> BodyText;
    TSharedPtr<SVerticalBox> ChoiceBox;
    TArray<TSharedPtr<SButton>> FocusableButtons;
};
