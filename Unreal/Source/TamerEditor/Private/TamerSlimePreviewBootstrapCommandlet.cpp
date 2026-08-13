#include "TamerSlimePreviewBootstrapCommandlet.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetToolsModule.h"
#include "AutomatedAssetImportData.h"
#include "Camera/CameraActor.h"
#include "Components/StaticMeshComponent.h"
#include "FileHelpers.h"
#include "Engine/Blueprint.h"
#include "Engine/DirectionalLight.h"
#include "Engine/Level.h"
#include "Engine/SkyLight.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"

#include "GameFramework/PlayerStart.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Misc/PackageName.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "TamerSlimePreviewActor.h"
#include "UObject/UnrealType.h"
#include "UObject/SavePackage.h"

namespace TamerSlimePreview
{
constexpr const TCHAR* MeshObjectPath = TEXT("/Game/Tamer/Characters/SlimeGreen/Tripo/MON_SlimeGreen_Tripo_Test/StaticMeshes/MON_SlimeGreen_Tripo_Test.MON_SlimeGreen_Tripo_Test");
constexpr const TCHAR* BlueprintPackageName = TEXT("/Game/Tamer/Characters/SlimeGreen/BP_SlimeGreen_TripoPreview");
constexpr const TCHAR* BlueprintObjectPath = TEXT("/Game/Tamer/Characters/SlimeGreen/BP_SlimeGreen_TripoPreview.BP_SlimeGreen_TripoPreview");
constexpr const TCHAR* MapPackageName = TEXT("/Game/Tamer/Maps/L_SlimeGreen_TripoPreview");

bool SaveAsset(UObject* Asset)
{
    if (!Asset) return false;
    UPackage* Package = Asset->GetOutermost();
    Package->MarkPackageDirty();
    const FString Filename = FPackageName::LongPackageNameToFilename(Package->GetName(), FPackageName::GetAssetPackageExtension());
    FSavePackageArgs Args;
    Args.TopLevelFlags = RF_Public | RF_Standalone;
    Args.SaveFlags = SAVE_NoError;
    return UPackage::SavePackage(Package, Asset, *Filename, Args);
}

UStaticMesh* ImportMesh()
{
    const FString Source = FPaths::ConvertRelativePathToFull(FPaths::ProjectDir() / TEXT("../tools/asset-gen/out/MON_SlimeGreen_Tripo_Test.glb"));
    if (!FPaths::FileExists(Source))
    {
        UE_LOG(LogTemp, Error, TEXT("TAMER_SLIME_IMPORT_MISSING_SOURCE Path=%s"), *Source);
        return nullptr;
    }

    UAutomatedAssetImportData* ImportData = NewObject<UAutomatedAssetImportData>();
    ImportData->DestinationPath = TEXT("/Game/Tamer/Characters/SlimeGreen/Tripo");
    ImportData->Filenames = {Source};
    ImportData->bReplaceExisting = true;
    ImportData->bSkipReadOnly = true;
    const TArray<UObject*> Imported = FAssetToolsModule::GetModule().Get().ImportAssetsAutomated(ImportData);
    for (UObject* Asset : Imported)
    {
        if (UStaticMesh* Mesh = Cast<UStaticMesh>(Asset))
        {
            const bool bSaved = SaveAsset(Mesh);
            UE_LOG(LogTemp, Display, TEXT("TAMER_SLIME_IMPORTED_ASSET Path=%s Saved=%s"),
                *Mesh->GetPathName(), bSaved ? TEXT("true") : TEXT("false"));
            return bSaved ? Mesh : nullptr;
        }
    }
    return LoadObject<UStaticMesh>(nullptr, MeshObjectPath);
}

UBlueprint* CreatePreviewBlueprint(UStaticMesh* Mesh)
{
    UBlueprint* Blueprint = LoadObject<UBlueprint>(nullptr, BlueprintObjectPath);
    if (!Blueprint)
    {
        UPackage* Package = CreatePackage(BlueprintPackageName);
        Blueprint = FKismetEditorUtilities::CreateBlueprint(
            ATamerSlimePreviewActor::StaticClass(), Package, TEXT("BP_SlimeGreen_TripoPreview"),
            BPTYPE_Normal, UBlueprint::StaticClass(), UBlueprintGeneratedClass::StaticClass());
        if (Blueprint) FAssetRegistryModule::AssetCreated(Blueprint);
    }
    if (!Blueprint) return nullptr;

    ATamerSlimePreviewActor* Defaults = Blueprint->GeneratedClass
        ? Cast<ATamerSlimePreviewActor>(Blueprint->GeneratedClass->GetDefaultObject()) : nullptr;
    if (!Defaults) return nullptr;
    Defaults->PreviewMesh = Mesh;
    Defaults->PatrolDistance = 420.0f;
    Defaults->PatrolSpeed = 115.0f;
    Defaults->AttackInterval = 5.0f;
    FBlueprintEditorUtils::MarkBlueprintAsModified(Blueprint);
    FKismetEditorUtilities::CompileBlueprint(Blueprint);
    return Blueprint->Status == BS_Error || !SaveAsset(Blueprint) ? nullptr : Blueprint;
}

bool CreatePreviewMap(UBlueprint* Blueprint)
{
    UWorld* World = UEditorLoadingAndSavingUtils::NewBlankMap(false);
    if (!World || !Blueprint || !Blueprint->GeneratedClass) return false;

    UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    AActor* Floor = World->SpawnActor<AActor>(AActor::StaticClass(), FTransform(FRotator::ZeroRotator, FVector(0.0f, 0.0f, -55.0f)));
    UStaticMeshComponent* FloorMesh = Floor ? NewObject<UStaticMeshComponent>(Floor, TEXT("PreviewFloor")) : nullptr;
    if (!FloorMesh || !Cube) return false;
    Floor->AddInstanceComponent(FloorMesh);
    Floor->SetRootComponent(FloorMesh);
    FloorMesh->SetStaticMesh(Cube);
    FloorMesh->SetWorldScale3D(FVector(14.0f, 8.0f, 0.5f));
    FloorMesh->RegisterComponent();

    World->SpawnActor<AActor>(Blueprint->GeneratedClass, FVector(-420.0f, 0.0f, 0.0f), FRotator::ZeroRotator);
    World->SpawnActor<APlayerStart>(APlayerStart::StaticClass(), FVector(-900.0f, 0.0f, 160.0f), FRotator(0.0f, 0.0f, 0.0f));
    const FVector CameraLocation(-900.0f, -900.0f, 300.0f);
    const FVector CameraTarget(0.0f, 0.0f, 80.0f);
    if (ACameraActor* Camera = World->SpawnActor<ACameraActor>(ACameraActor::StaticClass(), CameraLocation, (CameraTarget - CameraLocation).Rotation()))
    {
        if (FByteProperty* AutoActivate = FindFProperty<FByteProperty>(ACameraActor::StaticClass(), TEXT("AutoActivateForPlayer")))
        {
            AutoActivate->SetPropertyValue_InContainer(Camera, static_cast<uint8>(EAutoReceiveInput::Player0));
        }
    }
    World->SpawnActor<ADirectionalLight>(ADirectionalLight::StaticClass(), FVector(0.0f, 0.0f, 500.0f), FRotator(-45.0f, -35.0f, 0.0f));
    World->SpawnActor<ASkyLight>(ASkyLight::StaticClass(), FVector(0.0f, 0.0f, 300.0f), FRotator::ZeroRotator);

    const bool bMapSaved = UEditorLoadingAndSavingUtils::SaveMap(World, MapPackageName);
    const bool bPackagesSaved = bMapSaved && UEditorLoadingAndSavingUtils::SaveDirtyPackages(true, true);
    return bMapSaved && bPackagesSaved;
}

bool Audit()
{
    UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, MeshObjectPath);
    UBlueprint* Blueprint = LoadObject<UBlueprint>(nullptr, BlueprintObjectPath);
    if (Blueprint) FKismetEditorUtilities::CompileBlueprint(Blueprint);
    UPackage* MapPackage = LoadPackage(nullptr, MapPackageName, LOAD_None);
    UWorld* World = MapPackage ? UWorld::FindWorldInPackage(MapPackage) : nullptr;
    int32 PreviewActorCount = 0;
    if (World && World->PersistentLevel)
    {
        for (AActor* Actor : World->PersistentLevel->Actors)
        {
            if (IsValid(Actor) && Actor->IsA<ATamerSlimePreviewActor>()) ++PreviewActorCount;
        }
    }
    const bool bValid = Mesh && Mesh->GetNumLODs() > 0 && Blueprint && Blueprint->Status != BS_Error
        && Blueprint->GeneratedClass && World && PreviewActorCount == 1;
    UE_LOG(LogTemp, Display, TEXT("TAMER_SLIME_PREVIEW_AUDIT Mesh=%s LODs=%d Blueprint=%s BlueprintStatus=%d Map=%s Actors=%d Valid=%s"),
        Mesh ? TEXT("true") : TEXT("false"), Mesh ? Mesh->GetNumLODs() : 0,
        Blueprint ? TEXT("true") : TEXT("false"), Blueprint ? static_cast<int32>(Blueprint->Status) : -1,
        World ? TEXT("true") : TEXT("false"), PreviewActorCount, bValid ? TEXT("true") : TEXT("false"));
    return bValid;
}
}

UTamerSlimePreviewBootstrapCommandlet::UTamerSlimePreviewBootstrapCommandlet()
{
    IsClient = false;
    IsEditor = true;
    IsServer = false;
    LogToConsole = true;
}

int32 UTamerSlimePreviewBootstrapCommandlet::Main(const FString& Params)
{
    using namespace TamerSlimePreview;
    if (FParse::Param(*Params, TEXT("AuditOnly"))) return Audit() ? 0 : 1;

    UStaticMesh* Mesh = ImportMesh();
    UBlueprint* Blueprint = Mesh ? CreatePreviewBlueprint(Mesh) : nullptr;
    const bool bMapSaved = Blueprint && CreatePreviewMap(Blueprint);
    const bool bValid = bMapSaved && Audit();
    UE_LOG(LogTemp, Display, TEXT("TAMER_SLIME_PREVIEW_BOOTSTRAP Mesh=%s Blueprint=%s MapSaved=%s Valid=%s"),
        Mesh ? TEXT("true") : TEXT("false"), Blueprint ? TEXT("true") : TEXT("false"),
        bMapSaved ? TEXT("true") : TEXT("false"), bValid ? TEXT("true") : TEXT("false"));
    return bValid ? 0 : 1;
}