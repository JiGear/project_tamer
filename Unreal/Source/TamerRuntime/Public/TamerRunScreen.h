#pragma once

#include "Blueprint/UserWidget.h"
#include "TamerRunTypes.h"
#include "TamerRunScreen.generated.h"

class SBorder;
class STextBlock;
class SVerticalBox;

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
    UFUNCTION()
    void HandleRunStateChanged(const FTamerRunState& State);

    FReply HandleChoice(int32 ChoiceIndex);
    FReply HandleRouteNode(FName NodeId);

    TSharedPtr<SBorder> RootBorder;
    TSharedPtr<STextBlock> TitleText;
    TSharedPtr<STextBlock> BodyText;
    TSharedPtr<SVerticalBox> ChoiceBox;
};
