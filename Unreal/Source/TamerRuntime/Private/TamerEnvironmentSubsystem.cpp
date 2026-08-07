#include "TamerEnvironmentSubsystem.h"

#include "Components/PostProcessComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "TamerRunSubsystem.h"

namespace TamerEnvironment
{
constexpr float Perimeter = 1180.0f;
constexpr float Edge = 1080.0f;

struct FDecorationSpec
{
    const TCHAR* Name;
    const TCHAR* MeshPath;
    FVector Location;
    FRotator Rotation = FRotator::ZeroRotator;
    FVector Scale = FVector::OneVector;
};

void AddPreset(UTamerEnvironmentSubsystem& Subsystem, const TArray<FDecorationSpec>& Specs)
{
    for (const FDecorationSpec& Spec : Specs)
    {
        Subsystem.AddDecoration(Spec.Name, Spec.MeshPath, FTransform(Spec.Rotation, Spec.Location, Spec.Scale));
    }
}
}

void UTamerEnvironmentSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    if (!IsTamerLabWorld())
    {
        return;
    }

    if (UWorld* World = GetWorld())
    {
        if (UGameInstance* GameInstance = World->GetGameInstance())
        {
            RunSubsystem = GameInstance->GetSubsystem<UTamerRunSubsystem>();
        }
    }
    if (!RunSubsystem)
    {
        return;
    }

    RunSubsystem->OnRunStateChanged.AddDynamic(this, &UTamerEnvironmentSubsystem::HandleRunStateChanged);
    HandleRunStateChanged(RunSubsystem->GetRunState());
}

void UTamerEnvironmentSubsystem::Deinitialize()
{
    if (RunSubsystem)
    {
        RunSubsystem->OnRunStateChanged.RemoveDynamic(this, &UTamerEnvironmentSubsystem::HandleRunStateChanged);
    }
    ClearDressing();
    RunSubsystem = nullptr;
    CachedNodeId = NAME_None;
    CachedTheme = ETheme::None;
    Super::Deinitialize();
}

bool UTamerEnvironmentSubsystem::IsEpisodeOneDressingActive() const
{
    return IsValid(DressingOwner) && CachedTheme != ETheme::None;
}

FName UTamerEnvironmentSubsystem::GetCachedEnvironmentTheme() const
{
    switch (CachedTheme)
    {
    case ETheme::Grass: return TEXT("Grass");
    case ETheme::Fire: return TEXT("Fire");
    case ETheme::Water: return TEXT("Water");
    case ETheme::Boss: return TEXT("Boss");
    default: return NAME_None;
    }
}

int32 UTamerEnvironmentSubsystem::GetDressingMeshCount() const
{
    return DressingMeshes.Num();
}

void UTamerEnvironmentSubsystem::HandleRunStateChanged(const FTamerRunState& State)
{
    if (!IsTamerLabWorld())
    {
        return;
    }

    CachedNodeId = State.CurrentNodeId;
    ApplyTheme(ResolveTheme(State));
}

bool UTamerEnvironmentSubsystem::IsTamerLabWorld() const
{
    const UWorld* World = GetWorld();
    return World
        && World->IsGameWorld()
        && UGameplayStatics::GetCurrentLevelName(World, true).Equals(TEXT("L_TamerLab"), ESearchCase::CaseSensitive);
}

UTamerEnvironmentSubsystem::ETheme UTamerEnvironmentSubsystem::ResolveTheme(const FTamerRunState& State) const
{
    FTamerRunMapNode Node;
    if ((State.Phase == ETamerRunPhase::Boss)
        || (RunSubsystem && RunSubsystem->GetNode(State.CurrentNodeId, Node) && Node.NodeType == ETamerRunNodeType::Boss))
    {
        return ETheme::Boss;
    }

    const ETamerElement Element = RunSubsystem && RunSubsystem->GetNode(State.CurrentNodeId, Node)
        ? Node.Element
        : ETamerElement::Grass;
    switch (Element)
    {
    case ETamerElement::Fire: return ETheme::Fire;
    case ETamerElement::Water: return ETheme::Water;
    default: return ETheme::Grass;
    }
}

void UTamerEnvironmentSubsystem::ApplyTheme(ETheme NewTheme)
{
    if (CachedTheme == NewTheme && IsValid(DressingOwner))
    {
        return;
    }

    ClearDressing();
    CachedTheme = NewTheme;
    if (NewTheme != ETheme::None)
    {
        BuildDressing(NewTheme);
    }
}

void UTamerEnvironmentSubsystem::BuildDressing(ETheme Theme)
{
    UWorld* World = GetWorld();
    if (!World || !IsTamerLabWorld())
    {
        return;
    }

    FActorSpawnParameters SpawnParameters;
    SpawnParameters.Name = TEXT("TamerEnvironmentDressing");
    SpawnParameters.ObjectFlags = RF_Transient;
    SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    DressingOwner = World->SpawnActor<AActor>(AActor::StaticClass(), FTransform::Identity, SpawnParameters);
    if (!DressingOwner)
    {
        return;
    }
    DressingOwner->SetActorTickEnabled(false);
    DressingOwner->PrimaryActorTick.bCanEverTick = false;

    USceneComponent* Root = NewObject<USceneComponent>(DressingOwner, TEXT("EnvironmentRoot"));
    DressingOwner->AddInstanceComponent(Root);
    DressingOwner->SetRootComponent(Root);
    Root->SetMobility(EComponentMobility::Static);
    Root->RegisterComponent();

    using namespace TamerEnvironment;
    const TCHAR* LutPath = nullptr;
    switch (Theme)
    {
    case ETheme::Grass:
        AddPreset(*this, {
            {TEXT("GrassMountain"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Ground/BackgroundMountains/SM_BackgroundMountainA.SM_BackgroundMountainA"), FVector(0, Perimeter, 0), FRotator(0, 180, 0), FVector(2.2f)},
            {TEXT("GrassOak"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/Oak/SM_OakAdultD.SM_OakAdultD"), FVector(-Perimeter, -600, 0), FRotator(0, 25, 0)},
            {TEXT("GrassTree"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/GenericTrees/SM_GenericTreeB.SM_GenericTreeB"), FVector(Perimeter, 380, 0), FRotator(0, -30, 0)},
            {TEXT("GrassFern"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Plants/Ferns/SM_FernDClusterVariantB.SM_FernDClusterVariantB"), FVector(-Edge, 760, 0), FRotator(0, 80, 0), FVector(1.4f)},
            {TEXT("GrassRock"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Rocks/SM_RockBigC.SM_RockBigC"), FVector(Edge, -780, 0), FRotator(0, -70, 0)},
            {TEXT("GrassMound"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Ground/Mounds/SM_GrassMoundA.SM_GrassMoundA"), FVector(-720, Perimeter, 0), FRotator(0, 10, 0), FVector(1.6f)}
        });
        LutPath = TEXT("/Game/100_Luts_Pack_V2/LUTS/Variety/Landscape-.Landscape-");
        break;
    case ETheme::Fire:
        AddPreset(*this, {
            {TEXT("FireTree"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/GenericTrees/SM_GenericTreeD.SM_GenericTreeD"), FVector(-Perimeter, 520, 0), FRotator(0, 65, 0)},
            {TEXT("FireWillow"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/WeepingWillow/SM_WillowTreeAdultA.SM_WillowTreeAdultA"), FVector(Perimeter, -520, 0), FRotator(0, -45, 0)},
            {TEXT("FireDirt"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Ground/Mounds/SM_DirtMoundD.SM_DirtMoundD"), FVector(-760, Perimeter, 0), FRotator(0, 20, 0), FVector(1.5f)},
            {TEXT("FireRubble"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Arch/RuinedWalls/SM_RuinedWallRubbleA.SM_RuinedWallRubbleA"), FVector(780, Perimeter, 0), FRotator(0, 180, 0)},
            {TEXT("FireRock"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Rocks/SM_RockSmallE.SM_RockSmallE"), FVector(-Edge, -800, 0), FRotator(0, 120, 0), FVector(1.5f)},
            {TEXT("FireCamp"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Props/Campfire/SM_CampfireASmall.SM_CampfireASmall"), FVector(Edge, 820, 0), FRotator(0, -90, 0)}
        });
        LutPath = TEXT("/Game/100_Luts_Pack_V2/LUTS/Variety/Adventure.Adventure");
        break;
    case ETheme::Water:
        AddPreset(*this, {
            {TEXT("WaterBirch"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/Birch/SM_BirchTreeYoungCSimple.SM_BirchTreeYoungCSimple"), FVector(-Perimeter, -480, 0), FRotator(0, 20, 0), FVector(1.3f)},
            {TEXT("WaterWillow"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/WeepingWillow/SM_WillowTreeAdultA.SM_WillowTreeAdultA"), FVector(Perimeter, 560, 0), FRotator(0, 150, 0)},
            {TEXT("WaterBush"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Bushes/SM_BushA.SM_BushA"), FVector(-Edge, 760, 0), FRotator(0, -15, 0), FVector(1.6f)},
            {TEXT("WaterGrass"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/GrassLumps/SM_MixedGrassLumpLargeB.SM_MixedGrassLumpLargeB"), FVector(Edge, -760, 0), FRotator(0, 90, 0), FVector(1.6f)},
            {TEXT("WaterRoot"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/TreeRoots/SM_TreeRootB.SM_TreeRootB"), FVector(760, Perimeter, 0), FRotator(0, 180, 0)},
            {TEXT("WaterMound"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Ground/Mounds/SM_GrassMoundD.SM_GrassMoundD"), FVector(-800, Perimeter, 0), FRotator(0, 15, 0), FVector(1.5f)}
        });
        LutPath = TEXT("/Game/100_Luts_Pack_V2/LUTS/Variety/Afternoon.Afternoon");
        break;
    case ETheme::Boss:
        AddPreset(*this, {
            {TEXT("BossMountain"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Ground/BackgroundMountains/SM_BackgroundMountainA.SM_BackgroundMountainA"), FVector(0, Perimeter, 0), FRotator(0, 180, 0), FVector(2.5f)},
            {TEXT("BossWallLeft"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Arch/RuinedWalls/SM_RuinedWallA.SM_RuinedWallA"), FVector(-Perimeter, 220, 0), FRotator(0, 90, 0)},
            {TEXT("BossWallRight"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Arch/RuinedWalls/SM_RuinedWallA.SM_RuinedWallA"), FVector(Perimeter, -220, 0), FRotator(0, -90, 0)},
            {TEXT("BossStump"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/TreeStumps/SM_TreeStumpNormalC.SM_TreeStumpNormalC"), FVector(-Edge, -760, 0), FRotator(0, 50, 0), FVector(1.7f)},
            {TEXT("BossRock"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Rocks/SM_RockBigC.SM_RockBigC"), FVector(Edge, 760, 0), FRotator(0, -40, 0), FVector(1.4f)},
            {TEXT("BossGrass"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/GrassLumps/SM_GrassLumpLargeFTall.SM_GrassLumpLargeFTall"), FVector(-700, Perimeter, 0), FRotator(0, 0, 0), FVector(1.6f)}
        });
        LutPath = TEXT("/Game/100_Luts_Pack_V2/LUTS/Variety/Adventure.Adventure");
        break;
    default:
        return;
    }

    if (LutPath)
    {
        if (UTexture* Lut = LoadObject<UTexture>(nullptr, LutPath))
        {
            ColorGrade = NewObject<UPostProcessComponent>(DressingOwner, TEXT("EnvironmentColorGrade"));
            DressingOwner->AddInstanceComponent(ColorGrade);
            ColorGrade->bUnbound = true;
            ColorGrade->Settings.ColorGradingLUT = Lut;
            ColorGrade->Settings.ColorGradingIntensity = 0.12f;
            ColorGrade->RegisterComponent();
        }
    }
}

void UTamerEnvironmentSubsystem::ClearDressing()
{
    DressingMeshes.Reset();
    ColorGrade = nullptr;
    if (IsValid(DressingOwner))
    {
        DressingOwner->Destroy();
    }
    DressingOwner = nullptr;
}

UStaticMeshComponent* UTamerEnvironmentSubsystem::AddDecoration(
    const TCHAR* ComponentName,
    const TCHAR* MeshPath,
    const FTransform& Transform)
{
    if (!IsValid(DressingOwner))
    {
        return nullptr;
    }

    UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, MeshPath);
    if (!Mesh)
    {
        return nullptr;
    }

    UStaticMeshComponent* Component = NewObject<UStaticMeshComponent>(DressingOwner, FName(ComponentName));
    if (!Component)
    {
        return nullptr;
    }
    DressingOwner->AddInstanceComponent(Component);
    Component->SetupAttachment(DressingOwner->GetRootComponent());
    Component->SetMobility(EComponentMobility::Static);
    Component->SetStaticMesh(Mesh);
    Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Component->SetGenerateOverlapEvents(false);
    Component->SetCanEverAffectNavigation(false);
    Component->PrimaryComponentTick.bCanEverTick = false;
    Component->SetRelativeTransform(Transform);
    Component->RegisterComponent();
    DressingMeshes.Add(Component);
    return Component;
}
