#pragma once

#include "Engine/DataAsset.h"
#include "TamerAudioProfile.generated.h"

class USoundBase;

UCLASS(BlueprintType)
class TAMERRUNTIME_API UTamerAudioProfile final : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Movement")
    TSoftObjectPtr<USoundBase> Footstep;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Movement")
    TSoftObjectPtr<USoundBase> Land;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Actions")
    TSoftObjectPtr<USoundBase> Command;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Actions")
    TSoftObjectPtr<USoundBase> BasicAttack;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Actions")
    TSoftObjectPtr<USoundBase> Skill1;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Actions")
    TSoftObjectPtr<USoundBase> Skill2;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Actions")
    TSoftObjectPtr<USoundBase> Hit;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Actions")
    TSoftObjectPtr<USoundBase> DownDeath;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Actions")
    TSoftObjectPtr<USoundBase> Revive;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|UI")
    TSoftObjectPtr<USoundBase> UIConfirm;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Transitions")
    TSoftObjectPtr<USoundBase> WaveTransition;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Transitions")
    TSoftObjectPtr<USoundBase> RouteTransition;

    // Non-spatial, theme-scoped ambience. The environment subsystem owns the sole live component.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Ambience")
    TSoftObjectPtr<USoundBase> GrassAmbient;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Ambience")
    TSoftObjectPtr<USoundBase> FireAmbient;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Ambience")
    TSoftObjectPtr<USoundBase> WaterAmbient;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Ambience")
    TSoftObjectPtr<USoundBase> BossAmbient;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Ambience", meta=(ClampMin="0.0", ClampMax="1.0"))
    float AmbientVolume = 0.18f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Footsteps", meta=(ClampMin="0.0"))
    float FootstepDistance = 120.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Footsteps", meta=(ClampMin="0.0"))
    float MinimumFootstepSpeed = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Audio|Footsteps", meta=(ClampMin="0.0"))
    float MinimumFootstepInterval = 0.20f;
};
