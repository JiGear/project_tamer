#include "TamerEnvironmentSubsystem.h"

#include "Components/AudioComponent.h"
#include "Components/PostProcessComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "Sound/SoundBase.h"
#include "TamerAudioProfile.h"
#include "TamerRunSubsystem.h"

namespace TamerEnvironment
{
constexpr float Perimeter = 1180.0f;
constexpr float Edge = 1080.0f;
constexpr float BackgroundDistance = 7500.0f;

struct FDecorationSpec
{
    const TCHAR* Name;
    FName MeshKey;
    FVector Location;
    FRotator Rotation = FRotator::ZeroRotator;
    FVector Scale = FVector::OneVector;
};

void AddPreset(UTamerEnvironmentSubsystem& Subsystem, const TArray<FDecorationSpec>& Specs)
{
    for (const FDecorationSpec& Spec : Specs)
    {
        Subsystem.AddDecoration(Spec.Name, Spec.MeshKey, FTransform(Spec.Rotation, Spec.Location, Spec.Scale));
    }
}
}

UTamerEnvironmentSubsystem::UTamerEnvironmentSubsystem()
{
    MeshAssets = {
        {TEXT("Mountain"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Ground/BackgroundMountains/SM_BackgroundMountainA.SM_BackgroundMountainA")))},
        {TEXT("Oak"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/Oak/SM_OakAdultD.SM_OakAdultD")))},
        {TEXT("TreeB"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/GenericTrees/SM_GenericTreeB.SM_GenericTreeB")))},
        {TEXT("TreeD"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/GenericTrees/SM_GenericTreeD.SM_GenericTreeD")))},
        {TEXT("Fern"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Plants/Ferns/SM_FernDClusterVariantB.SM_FernDClusterVariantB")))},
        {TEXT("RockBig"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Rocks/SM_RockBigC.SM_RockBigC")))},
        {TEXT("RockSmall"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Rocks/SM_RockSmallE.SM_RockSmallE")))},
        {TEXT("GrassMoundA"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Ground/Mounds/SM_GrassMoundA.SM_GrassMoundA")))},
        {TEXT("GrassMoundD"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Ground/Mounds/SM_GrassMoundD.SM_GrassMoundD")))},
        {TEXT("DirtMound"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Ground/Mounds/SM_DirtMoundD.SM_DirtMoundD")))},
        {TEXT("Willow"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/WeepingWillow/SM_WillowTreeAdultA.SM_WillowTreeAdultA")))},
        {TEXT("Rubble"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Arch/RuinedWalls/SM_RuinedWallRubbleA.SM_RuinedWallRubbleA")))},
        {TEXT("Wall"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Arch/RuinedWalls/SM_RuinedWallA.SM_RuinedWallA")))},
        {TEXT("Campfire"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Props/Campfire/SM_CampfireASmall.SM_CampfireASmall")))},
        {TEXT("Birch"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/Birch/SM_BirchTreeYoungCSimple.SM_BirchTreeYoungCSimple")))},
        {TEXT("Bush"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Bushes/SM_BushA.SM_BushA")))},
        {TEXT("MixedGrass"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/GrassLumps/SM_MixedGrassLumpLargeB.SM_MixedGrassLumpLargeB")))},
        {TEXT("TallGrass"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/GrassLumps/SM_GrassLumpLargeFTall.SM_GrassLumpLargeFTall")))},
        {TEXT("Root"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/TreeRoots/SM_TreeRootB.SM_TreeRootB")))},
        {TEXT("Stump"), TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/TreeStumps/SM_TreeStumpNormalC.SM_TreeStumpNormalC")))},
    };
    LutAssets = {
        {TEXT("Landscape"), TSoftObjectPtr<UTexture>(FSoftObjectPath(TEXT("/Game/100_Luts_Pack_V2/LUTS/Variety/Landscape-.Landscape-")))},
        {TEXT("Adventure"), TSoftObjectPtr<UTexture>(FSoftObjectPath(TEXT("/Game/100_Luts_Pack_V2/LUTS/Variety/Adventure.Adventure")))},
        {TEXT("Afternoon"), TSoftObjectPtr<UTexture>(FSoftObjectPath(TEXT("/Game/100_Luts_Pack_V2/LUTS/Variety/Afternoon.Afternoon")))},
    };
}

void UTamerEnvironmentSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
}

void UTamerEnvironmentSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
    Super::OnWorldBeginPlay(InWorld);
    if (&InWorld != GetWorld() || !IsTamerLabWorld())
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

    const ETheme NewTheme = ResolveTheme(State);
    ApplyTheme(NewTheme, State.CurrentNodeId, ResolveNodeVariant(State, NewTheme));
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

UTamerEnvironmentSubsystem::ENodeVariant UTamerEnvironmentSubsystem::ResolveNodeVariant(
    const FTamerRunState& State,
    ETheme Theme) const
{
    // These node IDs are the authored Episode 1 landmarks; all other nodes retain their element preset.
    if (State.CurrentNodeId == TEXT("R1_D1_START")) return ENodeVariant::Start;
    if (State.CurrentNodeId == TEXT("R1_D3_SHRINE")) return ENodeVariant::Shrine;
    if (State.CurrentNodeId == TEXT("R1_D4_LORE")) return ENodeVariant::Lore;
    if (State.CurrentNodeId == TEXT("R1_D3_TREASURE")) return ENodeVariant::Treasure;
    if (State.CurrentNodeId == TEXT("R1_D3_AUGMENT")) return ENodeVariant::Augment;

    FTamerRunMapNode Node;
    if (RunSubsystem && RunSubsystem->GetNode(State.CurrentNodeId, Node)
        && Node.NodeType == ETamerRunNodeType::Rest)
    {
        return ENodeVariant::Camp;
    }

    switch (Theme)
    {
    case ETheme::Fire: return ENodeVariant::Fire;
    case ETheme::Water: return ENodeVariant::Water;
    case ETheme::Boss: return ENodeVariant::Boss;
    default: return ENodeVariant::Grass;
    }
}

void UTamerEnvironmentSubsystem::ApplyTheme(ETheme NewTheme, FName NewNodeId, ENodeVariant NewVariant)
{
    if (CachedTheme == NewTheme && CachedNodeId == NewNodeId && IsValid(DressingOwner))
    {
        return;
    }

    ClearDressing();
    CachedTheme = NewTheme;
    CachedNodeId = NewNodeId;
    if (NewTheme != ETheme::None)
    {
        BuildDressing(NewTheme, NewVariant);
    }
}

void UTamerEnvironmentSubsystem::BuildDressing(ETheme Theme, ENodeVariant Variant)
{
    UWorld* World = GetWorld();
    if (!World || !IsTamerLabWorld())
    {
        return;
    }

    FActorSpawnParameters SpawnParameters;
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
    FName LutKey = NAME_None;
    switch (Variant)
    {
    case ENodeVariant::Start:
        AddPreset(*this, {
            {TEXT("StartMountain"), TEXT("Mountain"), FVector(0, BackgroundDistance, 0), FRotator(0, 180, 0), FVector(2.2f)}, {TEXT("StartOak"), TEXT("Oak"), FVector(-Perimeter, -600, 0), FRotator(0, 25, 0)}, {TEXT("StartTree"), TEXT("TreeB"), FVector(Perimeter, 380, 0), FRotator(0, -30, 0)}, {TEXT("StartFern"), TEXT("Fern"), FVector(-Edge, 760, 0), FRotator(0, 80, 0), FVector(1.4f)}, {TEXT("StartRock"), TEXT("RockBig"), FVector(Edge, -780, 0), FRotator(0, -70, 0)}, {TEXT("StartMound"), TEXT("GrassMoundA"), FVector(-720, Perimeter, 0), FRotator(0, 10, 0), FVector(1.6f)}
        });
        LutKey = TEXT("Landscape");
        break;
    case ENodeVariant::Shrine:
        AddPreset(*this, {
            {TEXT("ShrineOak"), TEXT("Oak"), FVector(-Perimeter, 480, 0), FRotator(0, 30, 0), FVector(1.2f)},
            {TEXT("ShrineBirch"), TEXT("Birch"), FVector(Perimeter, 540, 0), FRotator(0, -25, 0), FVector(1.4f)},
            {TEXT("ShrineWallLeft"), TEXT("Wall"), FVector(-650, Perimeter, 0), FRotator(0, 180, 0), FVector(0.9f)},
            {TEXT("ShrineWallRight"), TEXT("Wall"), FVector(650, Perimeter, 0), FRotator(0, 180, 0), FVector(0.9f)},
            {TEXT("ShrineRoot"), TEXT("Root"), FVector(-Edge, -700, 0), FRotator(0, 70, 0), FVector(1.5f)},
            {TEXT("ShrineFern"), TEXT("Fern"), FVector(Edge, -760, 0), FRotator(0, -80, 0), FVector(1.8f)}
        });
        LutKey = TEXT("Landscape");
        break;
    case ENodeVariant::Camp:
        AddPreset(*this, {
            {TEXT("CampFire"), TEXT("Campfire"), FVector(0, 860, 0), FRotator(0, 180, 0), FVector(1.25f)},
            {TEXT("CampStumpLeft"), TEXT("Stump"), FVector(-760, 780, 0), FRotator(0, 35, 0), FVector(1.4f)},
            {TEXT("CampStumpRight"), TEXT("Stump"), FVector(760, 780, 0), FRotator(0, -45, 0), FVector(1.4f)},
            {TEXT("CampWillow"), TEXT("Willow"), FVector(-Perimeter, -420, 0), FRotator(0, 35, 0)},
            {TEXT("CampBirch"), TEXT("Birch"), FVector(Perimeter, -460, 0), FRotator(0, -30, 0), FVector(1.3f)},
            {TEXT("CampRock"), TEXT("RockSmall"), FVector(0, Perimeter, 0), FRotator(0, 10, 0), FVector(1.7f)}
        });
        LutKey = TEXT("Afternoon");
        break;
    case ENodeVariant::Lore:
        AddPreset(*this, {
            {TEXT("LoreWallLeft"), TEXT("Wall"), FVector(-Perimeter, 320, 0), FRotator(0, 90, 0)},
            {TEXT("LoreWallRight"), TEXT("Wall"), FVector(Perimeter, 520, 0), FRotator(0, -90, 0)},
            {TEXT("LoreRubble"), TEXT("Rubble"), FVector(-700, Perimeter, 0), FRotator(0, 170, 0), FVector(1.4f)},
            {TEXT("LoreRoot"), TEXT("Root"), FVector(780, Perimeter, 0), FRotator(0, -20, 0), FVector(1.7f)},
            {TEXT("LoreRock"), TEXT("RockBig"), FVector(-Edge, -760, 0), FRotator(0, 80, 0)},
            {TEXT("LoreGrass"), TEXT("TallGrass"), FVector(Edge, -740, 0), FRotator(0, -60, 0), FVector(1.7f)}
        });
        LutKey = TEXT("Adventure");
        break;
    case ENodeVariant::Fire:
        AddPreset(*this, {
            {TEXT("FireTree"), TEXT("TreeD"), FVector(-Perimeter, 520, 0), FRotator(0, 65, 0)}, {TEXT("FireWillow"), TEXT("Willow"), FVector(Perimeter, -520, 0), FRotator(0, -45, 0)}, {TEXT("FireDirt"), TEXT("DirtMound"), FVector(-1450, 1450, 0), FRotator(0, 20, 0), FVector(0.75f)}, {TEXT("FireRubble"), TEXT("Rubble"), FVector(780, Perimeter, 0), FRotator(0, 180, 0)}, {TEXT("FireRock"), TEXT("RockSmall"), FVector(-Edge, -800, 0), FRotator(0, 120, 0), FVector(1.5f)}, {TEXT("FireCamp"), TEXT("Campfire"), FVector(Edge, 820, 0), FRotator(0, -90, 0)}
        });
        LutKey = TEXT("Adventure");
        break;
    case ENodeVariant::Water:
        AddPreset(*this, {
            {TEXT("WaterBirch"), TEXT("Birch"), FVector(-Perimeter, -480, 0), FRotator(0, 20, 0), FVector(1.3f)}, {TEXT("WaterWillow"), TEXT("Willow"), FVector(Perimeter, 560, 0), FRotator(0, 150, 0)}, {TEXT("WaterBush"), TEXT("Bush"), FVector(-Edge, 760, 0), FRotator(0, -15, 0), FVector(1.6f)}, {TEXT("WaterGrass"), TEXT("MixedGrass"), FVector(Edge, -760, 0), FRotator(0, 90, 0), FVector(1.6f)}, {TEXT("WaterRoot"), TEXT("Root"), FVector(760, Perimeter, 0), FRotator(0, 180, 0)}, {TEXT("WaterMound"), TEXT("GrassMoundD"), FVector(-800, Perimeter, 0), FRotator(0, 15, 0), FVector(1.5f)}
        });
        LutKey = TEXT("Afternoon");
        break;
    case ENodeVariant::Treasure:
        AddPreset(*this, {
            {TEXT("TreasureWillow"), TEXT("Willow"), FVector(-Perimeter, 540, 0), FRotator(0, 40, 0)},
            {TEXT("TreasureRoot"), TEXT("Root"), FVector(Perimeter, -620, 0), FRotator(0, -70, 0), FVector(1.8f)},
            {TEXT("TreasureRockLeft"), TEXT("RockBig"), FVector(-Edge, -760, 0), FRotator(0, 55, 0), FVector(1.2f)},
            {TEXT("TreasureRockRight"), TEXT("RockSmall"), FVector(Edge, -760, 0), FRotator(0, -80, 0), FVector(2.0f)},
            {TEXT("TreasureGrass"), TEXT("MixedGrass"), FVector(0, Perimeter, 0), FRotator(0, 20, 0), FVector(2.0f)},
            {TEXT("TreasureMound"), TEXT("GrassMoundD"), FVector(-760, Perimeter, 0), FRotator(0, -10, 0), FVector(1.3f)}
        });
        LutKey = TEXT("Afternoon");
        break;
    case ENodeVariant::Augment:
        AddPreset(*this, {
            {TEXT("AugmentBirch"), TEXT("Birch"), FVector(-Perimeter, 580, 0), FRotator(0, 25, 0), FVector(1.45f)},
            {TEXT("AugmentBush"), TEXT("Bush"), FVector(Perimeter, -540, 0), FRotator(0, -30, 0), FVector(2.0f)},
            {TEXT("AugmentRoot"), TEXT("Root"), FVector(-780, Perimeter, 0), FRotator(0, 150, 0), FVector(1.6f)},
            {TEXT("AugmentFern"), TEXT("Fern"), FVector(780, Perimeter, 0), FRotator(0, -135, 0), FVector(2.0f)},
            {TEXT("AugmentGrass"), TEXT("TallGrass"), FVector(-Edge, -720, 0), FRotator(0, 55, 0), FVector(1.8f)},
            {TEXT("AugmentMound"), TEXT("GrassMoundA"), FVector(Edge, -760, 0), FRotator(0, -25, 0), FVector(1.6f)}
        });
        LutKey = TEXT("Afternoon");
        break;
    case ENodeVariant::Boss:
        AddPreset(*this, {
            {TEXT("BossMountain"), TEXT("Mountain"), FVector(0, BackgroundDistance, 0), FRotator(0, 180, 0), FVector(2.5f)}, {TEXT("BossWallLeft"), TEXT("Wall"), FVector(-Perimeter, 220, 0), FRotator(0, 90, 0)}, {TEXT("BossWallRight"), TEXT("Wall"), FVector(Perimeter, -220, 0), FRotator(0, -90, 0)}, {TEXT("BossStump"), TEXT("Stump"), FVector(-Edge, -760, 0), FRotator(0, 50, 0), FVector(1.7f)}, {TEXT("BossRock"), TEXT("RockBig"), FVector(Edge, 760, 0), FRotator(0, -40, 0), FVector(1.4f)}, {TEXT("BossGrass"), TEXT("TallGrass"), FVector(-700, Perimeter, 0), FRotator(0, 0, 0), FVector(1.6f)}
        });
        LutKey = TEXT("Adventure");
        break;
    case ENodeVariant::Grass:
        AddPreset(*this, {
            {TEXT("GrassOak"), TEXT("Oak"), FVector(-Perimeter, -600, 0), FRotator(0, 25, 0)},
            {TEXT("GrassTree"), TEXT("TreeB"), FVector(Perimeter, 380, 0), FRotator(0, -30, 0)},
            {TEXT("GrassFern"), TEXT("Fern"), FVector(-Edge, 760, 0), FRotator(0, 80, 0), FVector(1.4f)},
            {TEXT("GrassRock"), TEXT("RockBig"), FVector(Edge, -780, 0), FRotator(0, -70, 0)},
            {TEXT("GrassMound"), TEXT("GrassMoundA"), FVector(-720, Perimeter, 0), FRotator(0, 10, 0), FVector(1.6f)}
        });
        LutKey = TEXT("Landscape");
        break;
    default:
        return;
    }

    if (const TSoftObjectPtr<UTexture>* LutReference = LutAssets.Find(LutKey))
    {
        if (UTexture* Lut = LutReference->LoadSynchronous())
        {
            ColorGrade = NewObject<UPostProcessComponent>(DressingOwner, TEXT("EnvironmentColorGrade"));
            DressingOwner->AddInstanceComponent(ColorGrade);
            ColorGrade->bUnbound = true;
            ColorGrade->Settings.bOverride_ColorGradingLUT = true;
            ColorGrade->Settings.bOverride_ColorGradingIntensity = true;
            ColorGrade->Settings.ColorGradingLUT = Lut;
            ColorGrade->Settings.ColorGradingIntensity = 0.12f;
            ColorGrade->RegisterComponent();
        }
    }

    const UTamerAudioProfile* AudioProfile = LoadObject<UTamerAudioProfile>(
        nullptr, TEXT("/Game/Tamer/Presentation/Audio/DA_Q01_AudioProfile.DA_Q01_AudioProfile"));
    const TSoftObjectPtr<USoundBase>* AmbientReference = nullptr;
    if (AudioProfile)
    {
        switch (Theme)
        {
        case ETheme::Grass: AmbientReference = &AudioProfile->GrassAmbient; break;
        case ETheme::Fire: AmbientReference = &AudioProfile->FireAmbient; break;
        case ETheme::Water: AmbientReference = &AudioProfile->WaterAmbient; break;
        case ETheme::Boss: AmbientReference = &AudioProfile->BossAmbient; break;
        default: break;
        }
    }
    if (AmbientReference)
    {
        if (USoundBase* AmbientSound = AmbientReference->LoadSynchronous())
        {
            AmbientAudio = NewObject<UAudioComponent>(DressingOwner, TEXT("ThemeAmbient"));
            DressingOwner->AddInstanceComponent(AmbientAudio);
            AmbientAudio->bAllowSpatialization = false;
            AmbientAudio->bAutoActivate = false;
            AmbientAudio->bAutoDestroy = false;
            AmbientAudio->SetSound(AmbientSound);
            AmbientAudio->SetVolumeMultiplier(AudioProfile->AmbientVolume);
            AmbientAudio->RegisterComponent();
            AmbientAudio->Play();
        }
    }

}

void UTamerEnvironmentSubsystem::ClearDressing()
{
    DressingMeshes.Reset();
    ColorGrade = nullptr;
    if (IsValid(AmbientAudio))
    {
        AmbientAudio->Stop();
        AmbientAudio->DestroyComponent();
    }
    AmbientAudio = nullptr;
    if (IsValid(LeafEffect))
    {
        LeafEffect->Deactivate();
        LeafEffect->DestroyComponent();
    }
    LeafEffect = nullptr;
    if (IsValid(DressingOwner))
    {
        DressingOwner->Destroy();
    }
    DressingOwner = nullptr;
}

UStaticMeshComponent* UTamerEnvironmentSubsystem::AddDecoration(
    const TCHAR* ComponentName,
    FName MeshKey,
    const FTransform& Transform)
{
    if (!IsValid(DressingOwner))
    {
        return nullptr;
    }

    const TSoftObjectPtr<UStaticMesh>* MeshReference = MeshAssets.Find(MeshKey);
    UStaticMesh* Mesh = MeshReference ? MeshReference->LoadSynchronous() : nullptr;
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
    Component->SetCastShadow(false);
    Component->SetAffectDistanceFieldLighting(false);
    Component->SetGenerateOverlapEvents(false);
    Component->SetCanEverAffectNavigation(false);
    Component->PrimaryComponentTick.bCanEverTick = false;
    Component->SetRelativeTransform(Transform);
    Component->RegisterComponent();
    DressingMeshes.Add(Component);
    return Component;
}
