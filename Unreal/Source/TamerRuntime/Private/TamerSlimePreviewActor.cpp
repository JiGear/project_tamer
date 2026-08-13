#include "TamerSlimePreviewActor.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"

ATamerSlimePreviewActor::ATamerSlimePreviewActor()
{
    PrimaryActorTick.bCanEverTick = true;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);
    AnimatedRoot = CreateDefaultSubobject<USceneComponent>(TEXT("AnimatedRoot"));
    AnimatedRoot->SetupAttachment(SceneRoot);
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SlimeMesh"));
    MeshComponent->SetupAttachment(AnimatedRoot);
    MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    MeshComponent->SetGenerateOverlapEvents(false);
    MeshComponent->SetCanEverAffectNavigation(false);
}

void ATamerSlimePreviewActor::BeginPlay()
{
    Super::BeginPlay();
    PatrolOrigin = GetActorLocation();
    PatrolPlaneZ = PatrolOrigin.Z;
    if (PreviewMesh)
    {
        MeshComponent->SetStaticMesh(PreviewMesh);
        const FBoxSphereBounds Bounds = PreviewMesh->GetBounds();
        const float SourceHeight = Bounds.BoxExtent.Z * 2.0f;
        if (SourceHeight > UE_KINDA_SMALL_NUMBER)
        {
            const float UniformScale = 140.0f / SourceHeight;
            MeshComponent->SetRelativeScale3D(FVector(UniformScale));
            MeshComponent->SetRelativeLocation(FVector(0.0f, 0.0f, -(Bounds.Origin.Z - Bounds.BoxExtent.Z) * UniformScale));
        }
    }
}

void ATamerSlimePreviewActor::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!FMath::IsFinite(DeltaSeconds) || DeltaSeconds <= 0.0f) return;
    const float SafeDelta = FMath::Min(DeltaSeconds, 0.25f);
    AttackClock += SafeDelta;
    if (AttackElapsed < 0.0f && AttackClock >= AttackInterval) { AttackClock = 0.0f; AttackElapsed = 0.0f; }

    FTamerSlimeLocomotionConfig Config;
    Config.PatrolDistance = PatrolDistance;
    Config.MaxSpeed = PatrolSpeed;
    Config.Acceleration = PatrolAcceleration;
    Config.Deceleration = PatrolDeceleration;
    Config.TurnCompressionDuration = TurnCompressionDuration;
    Config.StrideLength = StrideLength;
    const bool bAttackActive = AttackElapsed >= 0.0f;
    const FTamerSlimeLocomotionOutput Locomotion = FTamerSlimeLocomotion::Step(Config, LocomotionState, SafeDelta, bAttackActive);

    float ForwardOffset = 0.0f;
    float VerticalOffset = Locomotion.VerticalOffset;
    FVector VisualScale = Locomotion.VisualScale;
    if (AttackElapsed >= 0.0f)
    {
        AttackElapsed += SafeDelta;
        if (AttackElapsed < 0.42f)
        {
            const float Alpha = AttackElapsed / 0.42f;
            VisualScale = FMath::Lerp(FVector::OneVector, FVector(1.24f, 1.24f, 0.62f), FMath::Sin(Alpha * UE_PI * 0.5f));
            VerticalOffset = 0.0f;
        }
        else if (AttackElapsed < 0.70f)
        {
            const float Alpha = (AttackElapsed - 0.42f) / 0.28f;
            ForwardOffset = FMath::Sin(Alpha * UE_PI * 0.5f) * 185.0f;
            VisualScale = FVector(0.78f, 0.78f, 1.32f);
            VerticalOffset = FMath::Sin(Alpha * UE_PI) * 34.0f;
        }
        else if (AttackElapsed < 1.22f)
        {
            const float Alpha = (AttackElapsed - 0.70f) / 0.52f;
            ForwardOffset = (1.0f - Alpha) * 185.0f;
            VisualScale = FMath::Lerp(FVector(1.18f, 1.18f, 0.72f), FVector::OneVector, Alpha);
        }
        else AttackElapsed = -1.0f;
    }

    const float CurrentFacing = FMath::Cos(FMath::DegreesToRadians(GetActorRotation().Yaw));
    if (!bAttackActive && static_cast<float>(Locomotion.Direction) * CurrentFacing < 0.0f)
        SetActorRotation(Locomotion.Direction > 0 ? FRotator::ZeroRotator : FRotator(0.0f, 180.0f, 0.0f));

    const FVector HorizontalLocation = PatrolOrigin + FVector(Locomotion.Offset, 0.0f, 0.0f);
    FHitResult FloorHit;
    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(TamerSlimeFloor), false, this);
    const FVector TraceStart(HorizontalLocation.X, HorizontalLocation.Y, PatrolPlaneZ + FloorTraceDistance * 0.5f);
    const FVector TraceEnd(HorizontalLocation.X, HorizontalLocation.Y, PatrolPlaneZ - FloorTraceDistance);
    if (GetWorld() && GetWorld()->LineTraceSingleByChannel(FloorHit, TraceStart, TraceEnd, ECC_Visibility, QueryParams) && FloorHit.bBlockingHit && FMath::IsFinite(FloorHit.ImpactPoint.Z))
        PatrolPlaneZ = FMath::FInterpConstantTo(PatrolPlaneZ, FloorHit.ImpactPoint.Z, SafeDelta, FloorFollowSpeed);

    SetActorLocation(FVector(HorizontalLocation.X, HorizontalLocation.Y, PatrolPlaneZ), false, nullptr, ETeleportType::None);
    AnimatedRoot->SetRelativeLocation(FVector(ForwardOffset, 0.0f, VerticalOffset));
    AnimatedRoot->SetRelativeScale3D(VisualScale);
}
