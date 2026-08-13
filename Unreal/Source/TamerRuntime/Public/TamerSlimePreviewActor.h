#pragma once

#include "GameFramework/Actor.h"
#include "TamerSlimePreviewActor.generated.h"

class USceneComponent;
class UStaticMesh;
class UStaticMeshComponent;

/** Self-contained no-rig slime preview: patrol bounce/squash plus a periodic attack telegraph/lunge/recover. */
UCLASS(Blueprintable)
class TAMERRUNTIME_API ATamerSlimePreviewActor final : public AActor
{
    GENERATED_BODY()

public:
    ATamerSlimePreviewActor();
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Slime")
    TObjectPtr<UStaticMesh> PreviewMesh;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Slime", meta=(ClampMin="50.0"))
    float PatrolDistance = 420.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Slime", meta=(ClampMin="10.0"))
    float PatrolSpeed = 115.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Slime", meta=(ClampMin="1.5"))
    float AttackInterval = 5.0f;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere, Category="Tamer|Slime")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category="Tamer|Slime")
    TObjectPtr<USceneComponent> AnimatedRoot;

    UPROPERTY(VisibleAnywhere, Category="Tamer|Slime")
    TObjectPtr<UStaticMeshComponent> MeshComponent;

    FVector PatrolOrigin = FVector::ZeroVector;
    float PatrolOffset = 0.0f;
    float PatrolDirection = 1.0f;
    float MovePhase = 0.0f;
    float AttackClock = 0.0f;
    float AttackElapsed = -1.0f;
};