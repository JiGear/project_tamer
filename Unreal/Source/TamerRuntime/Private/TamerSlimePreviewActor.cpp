#include "TamerSlimePreviewActor.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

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

    AttackClock += DeltaSeconds;
    if (AttackElapsed < 0.0f && AttackClock >= AttackInterval)
    {
        AttackClock = 0.0f;
        AttackElapsed = 0.0f;
    }

    MovePhase += DeltaSeconds * 7.0f;
    float ForwardOffset = 0.0f;
    float VerticalOffset = FMath::Max(0.0f, FMath::Sin(MovePhase)) * 22.0f;
    FVector VisualScale(1.0f + 0.06f * FMath::Cos(MovePhase), 1.0f + 0.06f * FMath::Cos(MovePhase), 1.0f - 0.09f * FMath::Cos(MovePhase));

    if (AttackElapsed >= 0.0f)
    {
        AttackElapsed += DeltaSeconds;
        if (AttackElapsed < 0.42f)
        {
            const float Alpha = AttackElapsed / 0.42f;
            VisualScale = FMath::Lerp(FVector(1.0f), FVector(1.24f, 1.24f, 0.62f), FMath::Sin(Alpha * UE_PI * 0.5f));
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
        else
        {
            AttackElapsed = -1.0f;
        }
    }
    else
    {
        PatrolOffset += PatrolDirection * PatrolSpeed * DeltaSeconds;
        if (FMath::Abs(PatrolOffset) >= PatrolDistance)
        {
            PatrolOffset = FMath::Clamp(PatrolOffset, -PatrolDistance, PatrolDistance);
            PatrolDirection *= -1.0f;
            SetActorRotation(PatrolDirection > 0.0f ? FRotator::ZeroRotator : FRotator(0.0f, 180.0f, 0.0f));
        }
    }

    SetActorLocation(PatrolOrigin + FVector(PatrolOffset, 0.0f, 0.0f));
    AnimatedRoot->SetRelativeLocation(FVector(ForwardOffset, 0.0f, VerticalOffset));
    AnimatedRoot->SetRelativeScale3D(VisualScale);
}