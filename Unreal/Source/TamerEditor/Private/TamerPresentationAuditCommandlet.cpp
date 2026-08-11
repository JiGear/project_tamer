#include "TamerPresentationAuditCommandlet.h"

#include "Components/ActorComponent.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Misc/ConfigCacheIni.h"
#include "Engine/Blueprint.h"
#include "Engine/SCS_Node.h"
#include "Engine/SimpleConstructionScript.h"
#include "Engine/StaticMesh.h"
#include "Engine/Texture.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Actor.h"
#include "Sound/SoundCue.h"
#include "Sound/SoundNodeWavePlayer.h"
#include "Sound/SoundWave.h"
#include "TamerAudioComponent.h"
#include "TamerAudioProfile.h"
#include "TamerEnvironmentSubsystem.h"
#include "TamerPresentationStyle.h"
#include "TamerRunScreen.h"
#include "TamerRunSubsystem.h"
#include "UObject/UnrealType.h"

namespace TamerPresentationAudit
{
bool Check(bool Condition, const TCHAR* Label)
{
    UE_LOG(LogTemp, Display, TEXT("TAMER_PRESENTATION_AUDIT_CHECK %s=%s"), Label, Condition ? TEXT("true") : TEXT("false"));
    return Condition;
}

template <typename T> bool LoadsAt(const TSoftObjectPtr<T>& Reference, const TCHAR* Expected)
{
    return !Reference.IsNull() && Reference.ToSoftObjectPath().ToString() == Expected && Reference.LoadSynchronous() != nullptr;
}

bool IsBoxAt(const FSlateBrush& Brush, const TCHAR* Expected)
{
    return Brush.DrawAs == ESlateBrushDrawType::Box && GetPathNameSafe(Brush.GetResourceObject()) == Expected;
}

bool SoundAt(const FSlateSound& Sound, const TCHAR* Expected)
{
    return GetPathNameSafe(Sound.GetResourceObject()) == Expected;
}

bool LoadsObjectAt(const TCHAR* Path)
{
    return LoadObject<UObject>(nullptr, Path) != nullptr;
}

bool HasDerivedLoopingCue(const TCHAR* CuePath, const TCHAR* WavePath)
{
    const USoundCue* Cue = LoadObject<USoundCue>(nullptr, CuePath);
    const USoundNodeWavePlayer* Player = Cue && Cue->AllNodes.Num() == 1
        ? Cast<USoundNodeWavePlayer>(Cue->AllNodes[0]) : nullptr;
    return Cue && Player && Cue->FirstNode == Player && Player->bLooping
        && GetPathNameSafe(Player->GetSoundWave()) == WavePath;
}

bool CueDependsOnWave(const TCHAR* CuePackage, const TCHAR* WavePackage)
{
    FAssetRegistryModule& Registry = FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));
    TArray<FName> Dependencies;
    Registry.Get().GetDependencies(FName(CuePackage), Dependencies, UE::AssetRegistry::EDependencyCategory::Package);
    bool bExpectedWaveFound = false;
    for (const FName Dependency : Dependencies)
    {
        const FString DependencyPath = Dependency.ToString();
        if (!DependencyPath.StartsWith(TEXT("/Game/Free_Sounds_Pack/wav/")))
        {
            continue;
        }
        if (DependencyPath != WavePackage)
        {
            return false;
        }
        bExpectedWaveFound = true;
    }
    return bExpectedWaveFound;
}

bool ValidateComponent(const TCHAR* ClassPath)
{
    UClass* Class = StaticLoadClass(AActor::StaticClass(), nullptr, ClassPath);
    UBlueprint* Blueprint = Class ? Cast<UBlueprint>(Class->ClassGeneratedBy) : nullptr;
    if (!Blueprint || !Blueprint->SimpleConstructionScript) return false;
    TArray<USCS_Node*> Matches;
    for (USCS_Node* Node : Blueprint->SimpleConstructionScript->GetAllNodes())
    {
        if (Node && Node->ComponentClass && Node->ComponentClass->IsChildOf(UTamerAudioComponent::StaticClass())) Matches.Add(Node);
    }
    const UTamerAudioComponent* Component = Matches.Num() == 1 ? Cast<UTamerAudioComponent>(Matches[0]->ComponentTemplate) : nullptr;
    return Matches.Num() == 1 && Component && Component->GetAudioProfile()
        && GetPathNameSafe(Component->GetAudioProfile()) == TEXT("/Game/Tamer/Presentation/Audio/DA_Q01_AudioProfile.DA_Q01_AudioProfile")
        && !Component->PrimaryComponentTick.bCanEverTick;
}

bool HasTrainerCameraContract()
{
    UBlueprint* Blueprint = LoadObject<UBlueprint>(nullptr, TEXT("/Game/Tamer/AI/Characters/BP_Trainer.BP_Trainer"));
    const ACharacter* Character = Blueprint && Blueprint->GeneratedClass
        ? Cast<ACharacter>(Blueprint->GeneratedClass->GetDefaultObject()) : nullptr;
    const UCapsuleComponent* Capsule = Character ? Character->GetCapsuleComponent() : nullptr;
    if (!Blueprint || !Blueprint->SimpleConstructionScript || !Blueprint->GeneratedClass || !Character || !Capsule)
    {
        return false;
    }

    TArray<USCS_Node*> BoomNodes;
    TArray<USCS_Node*> CameraNodes;
    for (USCS_Node* Node : Blueprint->SimpleConstructionScript->GetAllNodes())
    {
        if (Node && Node->ComponentClass && Node->ComponentClass->IsChildOf(USpringArmComponent::StaticClass()))
        {
            BoomNodes.Add(Node);
        }
        else if (Node && Node->ComponentClass && Node->ComponentClass->IsChildOf(UCameraComponent::StaticClass()))
        {
            CameraNodes.Add(Node);
        }
    }
    const USCS_Node* BoomNode = BoomNodes.Num() == 1 ? BoomNodes[0] : nullptr;
    const USCS_Node* CameraNode = CameraNodes.Num() == 1 ? CameraNodes[0] : nullptr;
    const USpringArmComponent* Boom = BoomNode ? Cast<USpringArmComponent>(BoomNode->ComponentTemplate) : nullptr;
    const UCameraComponent* Camera = CameraNode ? Cast<UCameraComponent>(CameraNode->ComponentTemplate) : nullptr;
    return BoomNode && CameraNode && Boom && Camera
        && BoomNode->GetVariableName() == TEXT("TamerCameraBoom")
        && CameraNode->GetVariableName() == TEXT("TamerFollowCamera")
        && BoomNode->bIsParentComponentNative
        && BoomNode->ParentComponentOrVariableName == Capsule->GetFName()
        && BoomNode->ParentComponentOwnerClassName.IsNone()
        && BoomNode->GetChildNodes().Contains(CameraNode)
        && !CameraNode->bIsParentComponentNative
        && CameraNode->ParentComponentOrVariableName.IsNone()
        && CameraNode->ParentComponentOwnerClassName.IsNone()
        && CameraNode->AttachToName == USpringArmComponent::SocketName
        && FMath::IsNearlyEqual(Boom->TargetArmLength, 350.0f)
        && Boom->bUsePawnControlRotation && Boom->bDoCollisionTest
        && !Camera->bUsePawnControlRotation && Camera->bAutoActivate;
}

bool HasTrainerPawnAndMeshContract()
{
    UBlueprint* GameMode = LoadObject<UBlueprint>(nullptr, TEXT("/Game/Tamer/Core/BP_TamerGameMode.BP_TamerGameMode"));
    UBlueprint* Trainer = LoadObject<UBlueprint>(nullptr, TEXT("/Game/Tamer/AI/Characters/BP_Trainer.BP_Trainer"));
    const AGameModeBase* GameModeDefault = GameMode && GameMode->GeneratedClass
        ? Cast<AGameModeBase>(GameMode->GeneratedClass->GetDefaultObject()) : nullptr;
    const ACharacter* TrainerDefault = Trainer && Trainer->GeneratedClass
        ? Cast<ACharacter>(Trainer->GeneratedClass->GetDefaultObject()) : nullptr;
    const USkeletalMeshComponent* Mesh = TrainerDefault ? TrainerDefault->GetMesh() : nullptr;
    return GameModeDefault && Trainer && Trainer->GeneratedClass
        && GameModeDefault->DefaultPawnClass == Trainer->GeneratedClass
        && Mesh && Mesh->GetSkeletalMeshAsset() && Mesh->IsVisible() && !Mesh->bHiddenInGame;
}

bool HasCookReferences()
{
    const UTamerEnvironmentSubsystem* Default = GetDefault<UTamerEnvironmentSubsystem>();
    struct FExpectedReference { const TCHAR* Key; const TCHAR* Path; };
    const FExpectedReference MeshReferences[] = {
        {TEXT("Mountain"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Ground/BackgroundMountains/SM_BackgroundMountainA.SM_BackgroundMountainA")},
        {TEXT("Oak"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/Oak/SM_OakAdultD.SM_OakAdultD")},
        {TEXT("TreeB"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/GenericTrees/SM_GenericTreeB.SM_GenericTreeB")},
        {TEXT("TreeD"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/GenericTrees/SM_GenericTreeD.SM_GenericTreeD")},
        {TEXT("Fern"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Plants/Ferns/SM_FernDClusterVariantB.SM_FernDClusterVariantB")},
        {TEXT("RockBig"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Rocks/SM_RockBigC.SM_RockBigC")},
        {TEXT("RockSmall"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Rocks/SM_RockSmallE.SM_RockSmallE")},
        {TEXT("GrassMoundA"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Ground/Mounds/SM_GrassMoundA.SM_GrassMoundA")},
        {TEXT("GrassMoundD"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Ground/Mounds/SM_GrassMoundD.SM_GrassMoundD")},
        {TEXT("DirtMound"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Ground/Mounds/SM_DirtMoundD.SM_DirtMoundD")},
        {TEXT("Willow"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/WeepingWillow/SM_WillowTreeAdultA.SM_WillowTreeAdultA")},
        {TEXT("Rubble"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Arch/RuinedWalls/SM_RuinedWallRubbleA.SM_RuinedWallRubbleA")},
        {TEXT("Wall"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Arch/RuinedWalls/SM_RuinedWallA.SM_RuinedWallA")},
        {TEXT("Campfire"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Props/Campfire/SM_CampfireASmall.SM_CampfireASmall")},
        {TEXT("Birch"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/Birch/SM_BirchTreeYoungCSimple.SM_BirchTreeYoungCSimple")},
        {TEXT("Bush"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Bushes/SM_BushA.SM_BushA")},
        {TEXT("MixedGrass"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/GrassLumps/SM_MixedGrassLumpLargeB.SM_MixedGrassLumpLargeB")},
        {TEXT("TallGrass"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/GrassLumps/SM_GrassLumpLargeFTall.SM_GrassLumpLargeFTall")},
        {TEXT("Root"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/TreeRoots/SM_TreeRootB.SM_TreeRootB")},
        {TEXT("Stump"), TEXT("/Game/VRS_LowPolyNatureEssentials/Meshes/Env/Trees/TreeStumps/SM_TreeStumpNormalC.SM_TreeStumpNormalC")},
    };
    const FExpectedReference LutReferences[] = {
        {TEXT("Landscape"), TEXT("/Game/100_Luts_Pack_V2/LUTS/Variety/Landscape-.Landscape-")},
        {TEXT("Adventure"), TEXT("/Game/100_Luts_Pack_V2/LUTS/Variety/Adventure.Adventure")},
        {TEXT("Afternoon"), TEXT("/Game/100_Luts_Pack_V2/LUTS/Variety/Afternoon.Afternoon")},
    };
    auto Validate = [Default]<typename AssetType>(const TCHAR* PropertyName, const FExpectedReference* References, int32 Count)
    {
        const FMapProperty* MapProperty = CastField<FMapProperty>(
            UTamerEnvironmentSubsystem::StaticClass()->FindPropertyByName(PropertyName));
        const FNameProperty* KeyProperty = MapProperty ? CastField<FNameProperty>(MapProperty->KeyProp) : nullptr;
        const FSoftObjectProperty* ValueProperty = MapProperty ? CastField<FSoftObjectProperty>(MapProperty->ValueProp) : nullptr;
        if (!Default || !MapProperty || !KeyProperty || !ValueProperty
            || ValueProperty->PropertyClass != AssetType::StaticClass())
        {
            return false;
        }

        FScriptMapHelper Map(MapProperty, MapProperty->ContainerPtrToValuePtr<void>(Default));
        if (Map.Num() != Count)
        {
            return false;
        }

        TMap<FName, FSoftObjectPath> ActualReferences;
        ActualReferences.Reserve(Map.Num());
        for (FScriptMapHelper::FIterator It = Map.CreateIterator(); It; ++It)
        {
            const FName Key = KeyProperty->GetPropertyValue(Map.GetKeyPtr(It));
            const FSoftObjectPtr& Reference = ValueProperty->GetPropertyValue(Map.GetValuePtr(It));
            if (Key.IsNone() || Reference.IsNull())
            {
                return false;
            }
            ActualReferences.Add(Key, Reference.ToSoftObjectPath());
        }

        for (int32 Index = 0; Index < Count; ++Index)
        {
            const FSoftObjectPath* ActualPath = ActualReferences.Find(FName(References[Index].Key));
            if (!ActualPath || ActualPath->ToString() != References[Index].Path
                || LoadObject<AssetType>(nullptr, *ActualPath->ToString()) == nullptr)
            {
                return false;
            }
        }
        return true;
    };
    return Validate.template operator()<UStaticMesh>(TEXT("MeshAssets"), MeshReferences, UE_ARRAY_COUNT(MeshReferences))
        && Validate.template operator()<UTexture>(TEXT("LutAssets"), LutReferences, UE_ARRAY_COUNT(LutReferences));
}

bool HasUnboundGrassLeafContract()
{
    const UTamerEnvironmentSubsystem* Default = GetDefault<UTamerEnvironmentSubsystem>();
    const FSoftObjectProperty* LeafProperty = CastField<FSoftObjectProperty>(
        UTamerEnvironmentSubsystem::StaticClass()->FindPropertyByName(TEXT("GrassLeafSystem")));
    if (!Default || !LeafProperty
        || GetPathNameSafe(LeafProperty->PropertyClass) != TEXT("/Script/Niagara.NiagaraSystem"))
    {
        return false;
    }
    const FSoftObjectPtr& LeafReference = LeafProperty->GetPropertyValue_InContainer(Default);
    return LeafReference.IsNull();
}

bool HasNoFreeParticleCookDirectory()
{
    TArray<FString> Directories;
    GConfig->GetArray(TEXT("/Script/UnrealEd.ProjectPackagingSettings"), TEXT("DirectoriesToAlwaysCook"), Directories, GGameIni);
    return !Directories.Contains(TEXT("(Path=\"/Game/FreeParticle_SoftTofu\")"));
}

bool HasNoVendorBlueprintDependencies(const TCHAR* BlueprintPackage)
{
    FAssetRegistryModule& Registry = FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));
    TArray<FName> Dependencies;
    Registry.Get().GetDependencies(FName(BlueprintPackage), Dependencies, UE::AssetRegistry::EDependencyCategory::Package);
    for (const FName Dependency : Dependencies)
    {
        const FString Path = Dependency.ToString();
        if (Path.StartsWith(TEXT("/Game/Free_Sounds_Pack/")) || Path.StartsWith(TEXT("/Game/VRS_LowPolyNatureEssentials/"))
            || Path.StartsWith(TEXT("/Game/Vefects/")) || Path.StartsWith(TEXT("/Game/FreeParticle_SoftTofu/"))) return false;
    }
    return true;
}
}

UTamerPresentationAuditCommandlet::UTamerPresentationAuditCommandlet()
{
    IsClient = false; IsEditor = true; IsServer = false; LogToConsole = true;
}

int32 UTamerPresentationAuditCommandlet::Main(const FString& Params)
{
    using namespace TamerPresentationAudit;
    UTamerAudioProfile* Profile = LoadObject<UTamerAudioProfile>(nullptr, TEXT("/Game/Tamer/Presentation/Audio/DA_Q01_AudioProfile.DA_Q01_AudioProfile"));
    bool bAudio = Profile
        && LoadsAt(Profile->Footstep, TEXT("/Game/Free_Sounds_Pack/cue/Wood_Move_2-1_Cue.Wood_Move_2-1_Cue"))
        && LoadsAt(Profile->Land, TEXT("/Game/Free_Sounds_Pack/cue/Rock_Impact_11_Cue.Rock_Impact_11_Cue"))
        && LoadsAt(Profile->Command, TEXT("/Game/Free_Sounds_Pack/cue/Interface_1-1_Cue.Interface_1-1_Cue"))
        && LoadsAt(Profile->UIConfirm, TEXT("/Game/Free_Sounds_Pack/cue/Interface_1-1_Cue.Interface_1-1_Cue"))
        && LoadsAt(Profile->BasicAttack, TEXT("/Game/Free_Sounds_Pack/cue/Whoosh_1-1_Cue.Whoosh_1-1_Cue"))
        && LoadsAt(Profile->Skill1, TEXT("/Game/Free_Sounds_Pack/cue/Whoosh_4-1_Cue.Whoosh_4-1_Cue"))
        && LoadsAt(Profile->Skill2, TEXT("/Game/Free_Sounds_Pack/cue/Fire_Whoosh_2-15_Cue.Fire_Whoosh_2-15_Cue"))
        && LoadsAt(Profile->Hit, TEXT("/Game/Free_Sounds_Pack/cue/Hit_Generic_2-1_Cue.Hit_Generic_2-1_Cue"))
        && LoadsAt(Profile->DownDeath, TEXT("/Game/Free_Sounds_Pack/cue/Creature_1-21_Cue.Creature_1-21_Cue"))
        && LoadsAt(Profile->Revive, TEXT("/Game/Free_Sounds_Pack/cue/Magical_Interface_5-1_Cue.Magical_Interface_5-1_Cue"))
        && LoadsAt(Profile->WaveTransition, TEXT("/Game/Free_Sounds_Pack/cue/Creature_1-21_Cue.Creature_1-21_Cue"))
        && LoadsAt(Profile->RouteTransition, TEXT("/Game/Free_Sounds_Pack/cue/Magical_Interface_5-1_Cue.Magical_Interface_5-1_Cue"))
        && LoadsAt(Profile->GrassAmbient, TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_GrassAmbient.SC_Q01_GrassAmbient"))
        && LoadsAt(Profile->FireAmbient, TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_FireAmbient.SC_Q01_FireAmbient"))
        && LoadsAt(Profile->WaterAmbient, TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_WaterAmbient.SC_Q01_WaterAmbient"))
        && LoadsAt(Profile->BossAmbient, TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_BossAmbient.SC_Q01_BossAmbient"))
        && FMath::IsNearlyEqual(Profile->AmbientVolume, 0.18f)
        && LoadsObjectAt(TEXT("/Game/Free_Sounds_Pack/wav/Wood_Move_2-1.Wood_Move_2-1"))
        && LoadsObjectAt(TEXT("/Game/Free_Sounds_Pack/wav/Rock_Impact_11.Rock_Impact_11"))
        && LoadsObjectAt(TEXT("/Game/Free_Sounds_Pack/wav/Interface_1-1.Interface_1-1"))
        && LoadsObjectAt(TEXT("/Game/Free_Sounds_Pack/wav/Whoosh_1-1.Whoosh_1-1"))
        && LoadsObjectAt(TEXT("/Game/Free_Sounds_Pack/wav/Whoosh_4-1.Whoosh_4-1"))
        && LoadsObjectAt(TEXT("/Game/Free_Sounds_Pack/wav/Fire_Whoosh_2-15.Fire_Whoosh_2-15"))
        && LoadsObjectAt(TEXT("/Game/Free_Sounds_Pack/wav/Hit_Generic_2-1.Hit_Generic_2-1"))
        && LoadsObjectAt(TEXT("/Game/Free_Sounds_Pack/wav/Creature_1-21.Creature_1-21"))
        && LoadsObjectAt(TEXT("/Game/Free_Sounds_Pack/wav/Magical_Interface_5-1.Magical_Interface_5-1"));
    bAudio &= LoadsObjectAt(TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Birds_Loop_04.Ambient_Birds_Loop_04"));
    bAudio &= LoadsObjectAt(TEXT("/Game/Free_Sounds_Pack/wav/Fire_Burning_Loop_2.Fire_Burning_Loop_2"));
    bAudio &= LoadsObjectAt(TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Water_Stream_Calm_3.Ambient_Water_Stream_Calm_3"));
    bAudio &= LoadsObjectAt(TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Rain_Moderate_Loop_1.Ambient_Rain_Moderate_Loop_1"));
    bAudio &= HasDerivedLoopingCue(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_GrassAmbient.SC_Q01_GrassAmbient"), TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Birds_Loop_04.Ambient_Birds_Loop_04"));
    bAudio &= HasDerivedLoopingCue(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_FireAmbient.SC_Q01_FireAmbient"), TEXT("/Game/Free_Sounds_Pack/wav/Fire_Burning_Loop_2.Fire_Burning_Loop_2"));
    bAudio &= HasDerivedLoopingCue(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_WaterAmbient.SC_Q01_WaterAmbient"), TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Water_Stream_Calm_3.Ambient_Water_Stream_Calm_3"));
    bAudio &= HasDerivedLoopingCue(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_BossAmbient.SC_Q01_BossAmbient"), TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Rain_Moderate_Loop_1.Ambient_Rain_Moderate_Loop_1"));
    UTamerPresentationStyle* Style = LoadObject<UTamerPresentationStyle>(nullptr, TEXT("/Game/Tamer/Presentation/UI/DA_Q01_PresentationStyle.DA_Q01_PresentationStyle"));
    const bool bTheme = Style
        && IsBoxAt(Style->PanelBrush, TEXT("/Game/Tamer/UI/PNG/Default/Panel/panel-000.panel-000"))
        && IsBoxAt(Style->NestedPanelBrush, TEXT("/Game/Tamer/UI/PNG/Default/Transparent_center/panel-transparent-center-000.panel-transparent-center-000"))
        && IsBoxAt(Style->AccentBrush, TEXT("/Game/Tamer/UI/PNG/Double/Border/panel-border-000.panel-border-000"))
        && IsBoxAt(Style->DividerBrush, TEXT("/Game/Tamer/UI/PNG/Default/Divider/divider-000.divider-000"))
        && IsBoxAt(Style->ReachableNodeBrush, TEXT("/Game/Tamer/UI/PNG/Double/Border/panel-border-000.panel-border-000"))
        && IsBoxAt(Style->LockedNodeBrush, TEXT("/Game/Tamer/UI/PNG/Default/Transparent_center/panel-transparent-center-000.panel-transparent-center-000"))
        && IsBoxAt(Style->ResolvedNodeBrush, TEXT("/Game/Tamer/UI/PNG/Default/Panel/panel-000.panel-000"))
        && SoundAt(Style->HoverSound, TEXT("/Game/Free_Sounds_Pack/cue/Interface_1-1_Cue.Interface_1-1_Cue"))
        && SoundAt(Style->ConfirmSound, TEXT("/Game/Free_Sounds_Pack/cue/Interface_1-1_Cue.Interface_1-1_Cue"))
        && SoundAt(Style->AcceptedRouteSound, TEXT("/Game/Free_Sounds_Pack/cue/Magical_Interface_5-1_Cue.Magical_Interface_5-1_Cue"));
    const bool bComponents = ValidateComponent(TEXT("/Game/Tamer/AI/Characters/BP_Trainer.BP_Trainer_C"))
        && ValidateComponent(TEXT("/Game/Tamer/AI/Characters/BP_LearningAI.BP_LearningAI_C"));
    const bool bTrainerCamera = HasTrainerCameraContract();
    const bool bTrainerPawnAndMesh = HasTrainerPawnAndMeshContract();
    const bool bEnvironmentContract = UTamerEnvironmentSubsystem::StaticClass() != nullptr && HasCookReferences()
        && HasUnboundGrassLeafContract() && HasNoFreeParticleCookDirectory();
    const bool bNoTick = !UTamerAudioComponent::StaticClass()->GetDefaultObject<UTamerAudioComponent>()->PrimaryComponentTick.bCanEverTick;
    const bool bFootstepConfig = bNoTick && Profile && Profile->FootstepDistance > 0.0f
        && Profile->MinimumFootstepSpeed > 0.0f && Profile->MinimumFootstepInterval > 0.0f;
    const bool bVendorGameplayRefs = HasNoVendorBlueprintDependencies(TEXT("/Game/Tamer/AI/Characters/BP_Trainer"))
        && HasNoVendorBlueprintDependencies(TEXT("/Game/Tamer/AI/Characters/BP_LearningAI"));
    const bool bRouteStylePath = UTamerRunScreen::StaticClass() != nullptr
        && UTamerRunSubsystem::GetDefaultPresentationStylePath().ToString()
            == TEXT("/Game/Tamer/Presentation/UI/DA_Q01_PresentationStyle.DA_Q01_PresentationStyle");
    bAudio &= CueDependsOnWave(TEXT("/Game/Free_Sounds_Pack/cue/Wood_Move_2-1_Cue"), TEXT("/Game/Free_Sounds_Pack/wav/Wood_Move_2-1"));
    bAudio &= CueDependsOnWave(TEXT("/Game/Free_Sounds_Pack/cue/Rock_Impact_11_Cue"), TEXT("/Game/Free_Sounds_Pack/wav/Rock_Impact_11"));
    bAudio &= CueDependsOnWave(TEXT("/Game/Free_Sounds_Pack/cue/Interface_1-1_Cue"), TEXT("/Game/Free_Sounds_Pack/wav/Interface_1-1"));
    bAudio &= CueDependsOnWave(TEXT("/Game/Free_Sounds_Pack/cue/Whoosh_1-1_Cue"), TEXT("/Game/Free_Sounds_Pack/wav/Whoosh_1-1"));
    bAudio &= CueDependsOnWave(TEXT("/Game/Free_Sounds_Pack/cue/Whoosh_4-1_Cue"), TEXT("/Game/Free_Sounds_Pack/wav/Whoosh_4-1"));
    bAudio &= CueDependsOnWave(TEXT("/Game/Free_Sounds_Pack/cue/Fire_Whoosh_2-15_Cue"), TEXT("/Game/Free_Sounds_Pack/wav/Fire_Whoosh_2-15"));
    bAudio &= CueDependsOnWave(TEXT("/Game/Free_Sounds_Pack/cue/Hit_Generic_2-1_Cue"), TEXT("/Game/Free_Sounds_Pack/wav/Hit_Generic_2-1"));
    bAudio &= CueDependsOnWave(TEXT("/Game/Free_Sounds_Pack/cue/Creature_1-21_Cue"), TEXT("/Game/Free_Sounds_Pack/wav/Creature_1-21"));
    bAudio &= CueDependsOnWave(TEXT("/Game/Free_Sounds_Pack/cue/Magical_Interface_5-1_Cue"), TEXT("/Game/Free_Sounds_Pack/wav/Magical_Interface_5-1"));
    bAudio &= CueDependsOnWave(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_GrassAmbient"), TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Birds_Loop_04"));
    bAudio &= CueDependsOnWave(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_FireAmbient"), TEXT("/Game/Free_Sounds_Pack/wav/Fire_Burning_Loop_2"));
    bAudio &= CueDependsOnWave(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_WaterAmbient"), TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Water_Stream_Calm_3"));
    bAudio &= CueDependsOnWave(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_BossAmbient"), TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Rain_Moderate_Loop_1"));
    bool bValid = Check(bAudio, TEXT("AudioProfile")); bValid &= Check(bComponents, TEXT("FeedbackComponents"));
    bValid &= Check(bTrainerCamera, TEXT("TrainerCamera")); bValid &= Check(bTrainerPawnAndMesh, TEXT("TrainerPawnAndMesh"));
    bValid &= Check(bTheme, TEXT("Theme")); bValid &= Check(bEnvironmentContract, TEXT("EnvironmentSubsystem")); bValid &= Check(bFootstepConfig, TEXT("FootstepConfig")); bValid &= Check(bVendorGameplayRefs, TEXT("VendorGameplayRefs")); bValid &= Check(bRouteStylePath, TEXT("RouteStylePath"));
    UE_LOG(LogTemp, Display, TEXT("TAMER_PRESENTATION_AUDIT_SUMMARY AudioProfile=%s FeedbackComponents=%s TrainerCamera=%s TrainerPawnAndMesh=%s FootstepConfig=%s EnvironmentSubsystem=%s Theme=%s RouteStylePath=%s VendorGameplayRefs=%d Valid=%s"), bAudio ? TEXT("true") : TEXT("false"), bComponents ? TEXT("true") : TEXT("false"), bTrainerCamera ? TEXT("true") : TEXT("false"), bTrainerPawnAndMesh ? TEXT("true") : TEXT("false"), bFootstepConfig ? TEXT("true") : TEXT("false"), bEnvironmentContract ? TEXT("true") : TEXT("false"), bTheme ? TEXT("true") : TEXT("false"), bRouteStylePath ? TEXT("true") : TEXT("false"), bVendorGameplayRefs ? 0 : 1, bValid ? TEXT("true") : TEXT("false"));
    return bValid ? 0 : 1;
}
