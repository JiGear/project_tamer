#pragma once

#include "GameFramework/Actor.h"
#include "TamerSlimeLocomotion.h"
#include "TamerSlimePreviewActor.generated.h"

class USceneComponent;
class UStaticMesh;
class UStaticMeshComponent;

/** Self-contained no-rig slime preview: grounded patrol rhythm plus a periodic attack telegraph/lunge/recover. */
UCLASS(Blueprintable)
class TAMERRUNTIME_API ATamerSlimePreviewActor final : public AActor
{
    GENERATED_BODY()
public:
    ATamerSlimePreviewActor();
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Slime") TObjectPtr<UStaticMesh> PreviewMesh;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Slime", meta=(ClampMin="50.0")) float PatrolDistance = 420.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Slime", meta=(ClampMin="10.0")) float PatrolSpeed = 115.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Slime|Locomotion", meta=(ClampMin="1.0")) float PatrolAcceleration = 230.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Slime|Locomotion", meta=(ClampMin="1.0")) float PatrolDeceleration = 330.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Slime|Locomotion", meta=(ClampMin="0.05", ClampMax="0.4")) float TurnCompressionDuration = 0.14f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Slime|Locomotion", meta=(ClampMin="20.0")) float StrideLength = 85.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Slime|Grounding", meta=(ClampMin="20.0")) float FloorTraceDistance = 180.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Slime|Grounding", meta=(ClampMin="1.0")) float FloorFollowSpeed = 260.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Tamer|Slime", meta=(ClampMin="1.5")) float AttackInterval = 5.0f;

protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY(VisibleAnywhere, Category="Tamer|Slime") TObjectPtr<USceneComponent> SceneRoot;
    UPROPERTY(VisibleAnywhere, Category="Tamer|Slime") TObjectPtr<USceneComponent> AnimatedRoot;
    UPROPERTY(VisibleAnywhere, Category="Tamer|Slime") TObjectPtr<UStaticMeshComponent> MeshComponent;
    FVector PatrolOrigin = FVector::ZeroVector;
    FTamerSlimeLocomotionState LocomotionState;
    float PatrolPlaneZ = 0.0f;
    float AttackClock = 0.0f;
    float AttackElapsed = -1.0f;
};
