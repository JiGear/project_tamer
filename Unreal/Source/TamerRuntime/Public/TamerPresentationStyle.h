#pragma once

#include "Engine/DataAsset.h"
#include "Styling/SlateBrush.h"
#include "Sound/SlateSound.h"
#include "TamerPresentationStyle.generated.h"

/** Shared, data-only presentation inputs. Every field is optional so native screens retain a procedural fallback. */
UCLASS(BlueprintType)
class TAMERRUNTIME_API UTamerPresentationStyle final : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Brushes")
    FSlateBrush PanelBrush;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Brushes")
    FSlateBrush NestedPanelBrush;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Brushes")
    FSlateBrush AccentBrush;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Brushes")
    FSlateBrush DividerBrush;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Brushes")
    FSlateBrush ReachableNodeBrush;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Brushes")
    FSlateBrush LockedNodeBrush;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Brushes")
    FSlateBrush ResolvedNodeBrush;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Palette")
    FLinearColor PanelTint = FLinearColor(0.015f, 0.025f, 0.04f, 0.96f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Palette")
    FLinearColor TitleColor = FLinearColor(0.78f, 0.94f, 1.0f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Palette")
    FLinearColor BodyColor = FLinearColor::White;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Palette")
    FLinearColor ReachableColor = FLinearColor(0.94f, 0.84f, 0.62f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Palette")
    FLinearColor LockedColor = FLinearColor(0.24f, 0.21f, 0.17f, 0.58f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Palette")
    FLinearColor ResolvedColor = FLinearColor(0.10f, 0.085f, 0.065f, 0.98f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Palette")
    FLinearColor CompletedEdgeColor = FLinearColor(0.95f, 0.76f, 0.10f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Typography", meta=(ClampMin="1"))
    int32 TitleFontSize = 30;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Typography", meta=(ClampMin="1"))
    int32 BodyFontSize = 18;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Audio")
    FSlateSound HoverSound;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Audio")
    FSlateSound ConfirmSound;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|Audio")
    FSlateSound AcceptedRouteSound;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|VFX")
    FSoftObjectPath RouteConfirmVFX;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Presentation|VFX")
    FSoftObjectPath RewardVFX;
};
