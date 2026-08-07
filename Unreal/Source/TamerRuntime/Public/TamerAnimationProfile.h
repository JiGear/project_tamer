#pragma once

#include "Engine/DataAsset.h"
#include "TamerAnimationProfile.generated.h"

class UAnimSequenceBase;

UCLASS(BlueprintType)
class TAMERRUNTIME_API UTamerAnimationProfile final : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Animation|Locomotion")
    TSoftObjectPtr<UAnimSequenceBase> Idle;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Animation|Locomotion")
    TSoftObjectPtr<UAnimSequenceBase> Move;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Animation|Locomotion")
    TSoftObjectPtr<UAnimSequenceBase> Jump;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Animation|Actions")
    TSoftObjectPtr<UAnimSequenceBase> Command;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Animation|Actions")
    TSoftObjectPtr<UAnimSequenceBase> Skill1;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Animation|Actions")
    TSoftObjectPtr<UAnimSequenceBase> Skill2;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Animation|Actions")
    TSoftObjectPtr<UAnimSequenceBase> Hit;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Animation|Actions")
    TSoftObjectPtr<UAnimSequenceBase> Death;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Animation|Playback")
    FName SlotName = TEXT("DefaultSlot");

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Animation|Playback", meta=(ClampMin="0.0"))
    float BlendInTime = 0.10f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Animation|Playback", meta=(ClampMin="0.0"))
    float BlendOutTime = 0.15f;
};
