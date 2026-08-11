#include "TamerPresentationBootstrapCommandlet.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Engine/Blueprint.h"
#include "Engine/SCS_Node.h"
#include "Engine/SimpleConstructionScript.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Misc/PackageName.h"
#include "Sound/SoundBase.h"
#include "Sound/SoundCue.h"
#include "Sound/SoundNodeWavePlayer.h"
#include "TamerAudioComponent.h"
#include "TamerAudioProfile.h"
#include "TamerPresentationStyle.h"
#include "UObject/SavePackage.h"

namespace TamerPresentationBootstrap
{
template <typename T>
T* LoadRequired(const TCHAR* Path, const TCHAR* Label)
{
    T* Asset = LoadObject<T>(nullptr, Path);
    if (!Asset)
    {
        UE_LOG(LogTemp, Error, TEXT("TAMER_PRESENTATION_BOOTSTRAP_MISSING Label=%s Path=%s"), Label, Path);
    }
    return Asset;
}

bool SaveObjectAsset(UObject* Asset)
{
    if (!Asset)
    {
        return false;
    }
    UPackage* Package = Asset->GetOutermost();
    Package->MarkPackageDirty();
    const FString Filename = FPackageName::LongPackageNameToFilename(
        Package->GetName(), FPackageName::GetAssetPackageExtension());
    FSavePackageArgs Args;
    Args.TopLevelFlags = RF_Public | RF_Standalone;
    Args.SaveFlags = SAVE_NoError;
    return UPackage::SavePackage(Package, Asset, *Filename, Args);
}

template <typename T>
T* FindOrCreate(const TCHAR* PackageName, const TCHAR* AssetName, bool& bCreated)
{
    bCreated = false;
    const FString ObjectPath = FString::Printf(TEXT("%s.%s"), PackageName, AssetName);
    const FString Filename = FPackageName::LongPackageNameToFilename(
        PackageName, FPackageName::GetAssetPackageExtension());
    if (FPaths::FileExists(Filename))
    {
        if (T* Existing = LoadObject<T>(nullptr, *ObjectPath)) return Existing;
        UE_LOG(LogTemp, Error, TEXT("TAMER_PRESENTATION_BOOTSTRAP_INVALID_EXISTING Asset=%s"), *ObjectPath);
        return nullptr;
    }
    UPackage* Package = CreatePackage(PackageName);
    T* Created = NewObject<T>(Package, AssetName, RF_Public | RF_Standalone);
    FAssetRegistryModule::AssetCreated(Created);
    bCreated = true;
    return Created;
}

bool SetBoxBrushIfDifferent(FSlateBrush& Brush, UObject* Texture)
{
    const bool bCorrect = Brush.GetResourceObject() == Texture && Brush.DrawAs == ESlateBrushDrawType::Box
        && Brush.Margin == FMargin(0.12f);
    if (bCorrect) return false;
    Brush.SetResourceObject(Texture);
    Brush.DrawAs = ESlateBrushDrawType::Box;
    Brush.Margin = FMargin(0.12f);
    return true;
}

bool ConfigureProfile(bool& bChanged)
{
    bool bCreated = false;
    UTamerAudioProfile* Profile = FindOrCreate<UTamerAudioProfile>(
        TEXT("/Game/Tamer/Presentation/Audio/DA_Q01_AudioProfile"), TEXT("DA_Q01_AudioProfile"), bCreated);
    const USoundBase* Footstep = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Wood_Move_2-1_Cue.Wood_Move_2-1_Cue"), TEXT("Footstep"));
    const USoundBase* Land = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Rock_Impact_11_Cue.Rock_Impact_11_Cue"), TEXT("Land"));
    const USoundBase* Interface = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Interface_1-1_Cue.Interface_1-1_Cue"), TEXT("Interface"));
    const USoundBase* Attack = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Whoosh_1-1_Cue.Whoosh_1-1_Cue"), TEXT("BasicAttack"));
    const USoundBase* Skill1 = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Whoosh_4-1_Cue.Whoosh_4-1_Cue"), TEXT("Skill1"));
    const USoundBase* Skill2 = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Fire_Whoosh_2-15_Cue.Fire_Whoosh_2-15_Cue"), TEXT("Skill2"));
    const USoundBase* Hit = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Hit_Generic_2-1_Cue.Hit_Generic_2-1_Cue"), TEXT("Hit"));
    const USoundBase* Creature = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Creature_1-21_Cue.Creature_1-21_Cue"), TEXT("Creature"));
    const USoundBase* Route = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Magical_Interface_5-1_Cue.Magical_Interface_5-1_Cue"), TEXT("RouteTransition"));
    const USoundBase* GrassAmbient = LoadRequired<USoundBase>(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_GrassAmbient.SC_Q01_GrassAmbient"), TEXT("GrassAmbient"));
    const USoundBase* FireAmbient = LoadRequired<USoundBase>(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_FireAmbient.SC_Q01_FireAmbient"), TEXT("FireAmbient"));
    const USoundBase* WaterAmbient = LoadRequired<USoundBase>(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_WaterAmbient.SC_Q01_WaterAmbient"), TEXT("WaterAmbient"));
    const USoundBase* BossAmbient = LoadRequired<USoundBase>(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_BossAmbient.SC_Q01_BossAmbient"), TEXT("BossAmbient"));
    if (!Profile || !Footstep || !Land || !Interface || !Attack || !Skill1 || !Skill2 || !Hit || !Creature || !Route
        || !GrassAmbient || !FireAmbient || !WaterAmbient || !BossAmbient) return false;
    auto Assign = [&bChanged](TSoftObjectPtr<USoundBase>& Target, const USoundBase* Value)
    { if (Target.Get() != Value) { Target = const_cast<USoundBase*>(Value); bChanged = true; } };
    bChanged = bCreated;
    Assign(Profile->Footstep, Footstep); Assign(Profile->Land, Land); Assign(Profile->Command, Interface); Assign(Profile->UIConfirm, Interface);
    Assign(Profile->BasicAttack, Attack); Assign(Profile->Skill1, Skill1); Assign(Profile->Skill2, Skill2); Assign(Profile->Hit, Hit);
    Assign(Profile->DownDeath, Creature); Assign(Profile->Revive, Route); Assign(Profile->WaveTransition, Creature); Assign(Profile->RouteTransition, Route);
    Assign(Profile->GrassAmbient, GrassAmbient); Assign(Profile->FireAmbient, FireAmbient);
    Assign(Profile->WaterAmbient, WaterAmbient); Assign(Profile->BossAmbient, BossAmbient);
    if (!FMath::IsNearlyEqual(Profile->AmbientVolume, 0.18f)) { Profile->AmbientVolume = 0.18f; bChanged = true; }
    return true;
}

bool ConfigureAmbientCue(const TCHAR* PackageName, const TCHAR* AssetName, const TCHAR* WavePath, bool& bChanged)
{
    bool bCreated = false;
    USoundCue* Cue = FindOrCreate<USoundCue>(PackageName, AssetName, bCreated);
    USoundWave* Wave = LoadRequired<USoundWave>(WavePath, AssetName);
    if (!Cue || !Wave) return false;

    USoundNodeWavePlayer* Player = Cue->AllNodes.Num() == 1 ? Cast<USoundNodeWavePlayer>(Cue->AllNodes[0]) : nullptr;
    const bool bCorrect = Player && Cue->FirstNode == Player && Player->GetSoundWave() == Wave && Player->bLooping;
    bChanged = bCreated;
    if (bCorrect) return true;

    Cue->Modify();
    Cue->AllNodes.Reset();
    Player = NewObject<USoundNodeWavePlayer>(Cue, TEXT("AmbientWavePlayer"));
    if (!Player) return false;
    Player->SetSoundWave(Wave);
    Player->bLooping = true;
    Cue->FirstNode = Player;
    Cue->AllNodes.Add(Player);
    bChanged = true;
    return true;
}

bool ConfigureStyle(bool& bChanged)
{
    bool bCreated = false;
    UTamerPresentationStyle* Style = FindOrCreate<UTamerPresentationStyle>(
        TEXT("/Game/Tamer/Presentation/UI/DA_Q01_PresentationStyle"), TEXT("DA_Q01_PresentationStyle"), bCreated);
    UObject* Panel = LoadRequired<UObject>(TEXT("/Game/Tamer/UI/PNG/Default/Panel/panel-000.panel-000"), TEXT("PanelTexture"));
    UObject* Nested = LoadRequired<UObject>(TEXT("/Game/Tamer/UI/PNG/Default/Transparent_center/panel-transparent-center-000.panel-transparent-center-000"), TEXT("NestedTexture"));
    UObject* Accent = LoadRequired<UObject>(TEXT("/Game/Tamer/UI/PNG/Double/Border/panel-border-000.panel-border-000"), TEXT("AccentTexture"));
    UObject* Divider = LoadRequired<UObject>(TEXT("/Game/Tamer/UI/PNG/Default/Divider/divider-000.divider-000"), TEXT("DividerTexture"));
    USoundBase* Interface = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Interface_1-1_Cue.Interface_1-1_Cue"), TEXT("StyleConfirm"));
    USoundBase* Route = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Magical_Interface_5-1_Cue.Magical_Interface_5-1_Cue"), TEXT("StyleRoute"));
    if (!Style || !Panel || !Nested || !Accent || !Divider || !Interface || !Route) return false;
    bChanged = bCreated;
    bChanged |= SetBoxBrushIfDifferent(Style->PanelBrush, Panel); bChanged |= SetBoxBrushIfDifferent(Style->NestedPanelBrush, Nested);
    bChanged |= SetBoxBrushIfDifferent(Style->AccentBrush, Accent); bChanged |= SetBoxBrushIfDifferent(Style->DividerBrush, Divider);
    bChanged |= SetBoxBrushIfDifferent(Style->ReachableNodeBrush, Accent); bChanged |= SetBoxBrushIfDifferent(Style->LockedNodeBrush, Nested); bChanged |= SetBoxBrushIfDifferent(Style->ResolvedNodeBrush, Panel);
    if (Style->HoverSound.GetResourceObject() != Interface) { Style->HoverSound.SetResourceObject(Interface); bChanged = true; }
    if (Style->ConfirmSound.GetResourceObject() != Interface) { Style->ConfirmSound.SetResourceObject(Interface); bChanged = true; }
    if (Style->AcceptedRouteSound.GetResourceObject() != Route) { Style->AcceptedRouteSound.SetResourceObject(Route); bChanged = true; }
    return true;
}

bool ConfigureTrainerCamera(UBlueprint* Blueprint, bool& bChanged)
{
    if (!Blueprint || !Blueprint->SimpleConstructionScript || !Blueprint->GeneratedClass)
    {
        return false;
    }

    const ACharacter* Character = Cast<ACharacter>(Blueprint->GeneratedClass->GetDefaultObject());
    const UCapsuleComponent* Capsule = Character ? Character->GetCapsuleComponent() : nullptr;
    if (!Capsule)
    {
        UE_LOG(LogTemp, Error, TEXT("TAMER_PRESENTATION_BOOTSTRAP_CAMERA_MISSING_CAPSULE Blueprint=%s"), *GetPathNameSafe(Blueprint));
        return false;
    }

    USimpleConstructionScript* SCS = Blueprint->SimpleConstructionScript;
    TArray<USCS_Node*> BoomNodes;
    TArray<USCS_Node*> CameraNodes;
    for (USCS_Node* Node : SCS->GetAllNodes())
    {
        if (!Node || !Node->ComponentClass)
        {
            continue;
        }
        if (Node->ComponentClass->IsChildOf(USpringArmComponent::StaticClass()))
        {
            BoomNodes.Add(Node);
        }
        else if (Node->ComponentClass->IsChildOf(UCameraComponent::StaticClass()))
        {
            CameraNodes.Add(Node);
        }
    }

    auto SelectPreferredNode = [](const TArray<USCS_Node*>& Nodes, FName ExpectedName) -> USCS_Node*
    {
        for (USCS_Node* Node : Nodes)
        {
            if (Node->GetVariableName() == ExpectedName)
            {
                return Node;
            }
        }
        return Nodes.IsEmpty() ? nullptr : Nodes[0];
    };

    constexpr const TCHAR* BoomVariableName = TEXT("TamerCameraBoom");
    constexpr const TCHAR* CameraVariableName = TEXT("TamerFollowCamera");
    USCS_Node* BoomNode = SelectPreferredNode(BoomNodes, BoomVariableName);
    USCS_Node* CameraNode = SelectPreferredNode(CameraNodes, CameraVariableName);
    for (USCS_Node* Node : BoomNodes)
    {
        if (Node != BoomNode)
        {
            SCS->RemoveNode(Node);
            bChanged = true;
        }
    }
    for (USCS_Node* Node : CameraNodes)
    {
        if (Node != CameraNode)
        {
            SCS->RemoveNode(Node);
            bChanged = true;
        }
    }

    if (!BoomNode)
    {
        BoomNode = SCS->CreateNode(USpringArmComponent::StaticClass(), BoomVariableName);
        SCS->AddNode(BoomNode);
        bChanged = true;
    }
    if (!CameraNode)
    {
        CameraNode = SCS->CreateNode(UCameraComponent::StaticClass(), CameraVariableName);
        BoomNode->AddChildNode(CameraNode);
        bChanged = true;
    }

    if (BoomNode->GetVariableName() != BoomVariableName)
    {
        BoomNode->SetVariableName(BoomVariableName);
        bChanged = true;
    }
    if (CameraNode->GetVariableName() != CameraVariableName)
    {
        CameraNode->SetVariableName(CameraVariableName);
        bChanged = true;
    }

    const bool bBoomAttachedToCapsule = BoomNode->bIsParentComponentNative
        && BoomNode->ParentComponentOrVariableName == Capsule->GetFName()
        && BoomNode->ParentComponentOwnerClassName.IsNone();
    if (!bBoomAttachedToCapsule)
    {
        BoomNode->SetParent(Capsule);
        bChanged = true;
    }

    const bool bCameraChildOfBoom = BoomNode->GetChildNodes().Contains(CameraNode)
        && !CameraNode->bIsParentComponentNative
        && CameraNode->ParentComponentOrVariableName.IsNone()
        && CameraNode->ParentComponentOwnerClassName.IsNone()
        && CameraNode->AttachToName == USpringArmComponent::SocketName;
    if (!bCameraChildOfBoom)
    {
        if (!BoomNode->GetChildNodes().Contains(CameraNode))
        {
            BoomNode->AddChildNode(CameraNode);
        }
        // Direct SCS children are represented by ChildNodes. SetParent(USCS_Node*) is
        // reserved for inherited SCS parents and creates cyclic fix-up metadata here.
        CameraNode->bIsParentComponentNative = false;
        CameraNode->ParentComponentOrVariableName = NAME_None;
        CameraNode->ParentComponentOwnerClassName = NAME_None;
        CameraNode->AttachToName = USpringArmComponent::SocketName;
        bChanged = true;
    }

    USpringArmComponent* Boom = Cast<USpringArmComponent>(BoomNode->ComponentTemplate);
    UCameraComponent* Camera = Cast<UCameraComponent>(CameraNode->ComponentTemplate);
    if (!Boom || !Camera)
    {
        return false;
    }
    if (!FMath::IsNearlyEqual(Boom->TargetArmLength, 350.0f)) { Boom->TargetArmLength = 350.0f; bChanged = true; }
    if (!Boom->bUsePawnControlRotation) { Boom->bUsePawnControlRotation = true; bChanged = true; }
    if (!Boom->bDoCollisionTest) { Boom->bDoCollisionTest = true; bChanged = true; }
    if (Camera->bUsePawnControlRotation) { Camera->bUsePawnControlRotation = false; bChanged = true; }
    if (!Camera->bAutoActivate) { Camera->SetAutoActivate(true); bChanged = true; }
    return true;
}

bool ConfigureBlueprint(const TCHAR* BlueprintPath, bool& bChanged)
{
    bChanged = false;
    UBlueprint* Blueprint = LoadRequired<UBlueprint>(BlueprintPath, TEXT("Blueprint"));
    UTamerAudioProfile* Profile = LoadRequired<UTamerAudioProfile>(TEXT("/Game/Tamer/Presentation/Audio/DA_Q01_AudioProfile.DA_Q01_AudioProfile"), TEXT("AudioProfile"));
    if (!Blueprint || !Profile || !Blueprint->SimpleConstructionScript) return false;
    TArray<USCS_Node*> Nodes = Blueprint->SimpleConstructionScript->GetAllNodes();
    TArray<USCS_Node*> AudioNodes;
    for (USCS_Node* Node : Nodes)
    {
        if (Node && Node->ComponentClass && Node->ComponentClass->IsChildOf(UTamerAudioComponent::StaticClass())) AudioNodes.Add(Node);
    }
    USCS_Node* AudioNode = AudioNodes.Num() ? AudioNodes[0] : Blueprint->SimpleConstructionScript->CreateNode(UTamerAudioComponent::StaticClass(), TEXT("TamerAudio"));
    for (int32 Index = AudioNodes.Num() - 1; Index > 0; --Index) { Blueprint->SimpleConstructionScript->RemoveNode(AudioNodes[Index]); bChanged = true; }
    if (AudioNodes.IsEmpty()) { Blueprint->SimpleConstructionScript->AddNode(AudioNode); bChanged = true; }
    UTamerAudioComponent* Template = Cast<UTamerAudioComponent>(AudioNode->ComponentTemplate);
    if (!Template) return false;
    if (Template->GetAudioProfile() != Profile) { if (!Template->SetAudioProfile(Profile)) return false; bChanged = true; }
    if (FCString::Strcmp(BlueprintPath, TEXT("/Game/Tamer/AI/Characters/BP_Trainer.BP_Trainer")) == 0
        && !ConfigureTrainerCamera(Blueprint, bChanged)) return false;
    if (!bChanged) return true;
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);
    FKismetEditorUtilities::CompileBlueprint(Blueprint);
    return Blueprint->Status != BS_Error;
}

bool SaveIfChanged(UObject* Asset, bool bChanged)
{
    return !bChanged || SaveObjectAsset(Asset);
}

bool PrevalidateInputs(bool& bAudioInputs, bool& bUiInputs, bool& bBlueprintInputs)
{
    const TCHAR* AudioAssets[] = {
        TEXT("/Game/Free_Sounds_Pack/cue/Wood_Move_2-1_Cue.Wood_Move_2-1_Cue"),
        TEXT("/Game/Free_Sounds_Pack/cue/Rock_Impact_11_Cue.Rock_Impact_11_Cue"),
        TEXT("/Game/Free_Sounds_Pack/cue/Interface_1-1_Cue.Interface_1-1_Cue"),
        TEXT("/Game/Free_Sounds_Pack/cue/Whoosh_1-1_Cue.Whoosh_1-1_Cue"),
        TEXT("/Game/Free_Sounds_Pack/cue/Whoosh_4-1_Cue.Whoosh_4-1_Cue"),
        TEXT("/Game/Free_Sounds_Pack/cue/Fire_Whoosh_2-15_Cue.Fire_Whoosh_2-15_Cue"),
        TEXT("/Game/Free_Sounds_Pack/cue/Hit_Generic_2-1_Cue.Hit_Generic_2-1_Cue"),
        TEXT("/Game/Free_Sounds_Pack/cue/Creature_1-21_Cue.Creature_1-21_Cue"),
        TEXT("/Game/Free_Sounds_Pack/cue/Magical_Interface_5-1_Cue.Magical_Interface_5-1_Cue"),
        TEXT("/Game/Free_Sounds_Pack/wav/Wood_Move_2-1.Wood_Move_2-1"),
        TEXT("/Game/Free_Sounds_Pack/wav/Rock_Impact_11.Rock_Impact_11"),
        TEXT("/Game/Free_Sounds_Pack/wav/Interface_1-1.Interface_1-1"),
        TEXT("/Game/Free_Sounds_Pack/wav/Whoosh_1-1.Whoosh_1-1"),
        TEXT("/Game/Free_Sounds_Pack/wav/Whoosh_4-1.Whoosh_4-1"),
        TEXT("/Game/Free_Sounds_Pack/wav/Fire_Whoosh_2-15.Fire_Whoosh_2-15"),
        TEXT("/Game/Free_Sounds_Pack/wav/Hit_Generic_2-1.Hit_Generic_2-1"),
        TEXT("/Game/Free_Sounds_Pack/wav/Creature_1-21.Creature_1-21"),
        TEXT("/Game/Free_Sounds_Pack/wav/Magical_Interface_5-1.Magical_Interface_5-1"),
        TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Birds_Loop_04.Ambient_Birds_Loop_04"),
        TEXT("/Game/Free_Sounds_Pack/wav/Fire_Burning_Loop_2.Fire_Burning_Loop_2"),
        TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Water_Stream_Calm_3.Ambient_Water_Stream_Calm_3"),
        TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Rain_Moderate_Loop_1.Ambient_Rain_Moderate_Loop_1"),
    };
    const TCHAR* UiAssets[] = {
        TEXT("/Game/Tamer/UI/PNG/Default/Panel/panel-000.panel-000"),
        TEXT("/Game/Tamer/UI/PNG/Default/Transparent_center/panel-transparent-center-000.panel-transparent-center-000"),
        TEXT("/Game/Tamer/UI/PNG/Double/Border/panel-border-000.panel-border-000"),
        TEXT("/Game/Tamer/UI/PNG/Default/Divider/divider-000.divider-000"),
    };
    const TCHAR* BlueprintAssets[] = {
        TEXT("/Game/Tamer/AI/Characters/BP_Trainer.BP_Trainer"),
        TEXT("/Game/Tamer/AI/Characters/BP_LearningAI.BP_LearningAI"),
    };
    auto Validate = [](const TCHAR* const* Paths, int32 Count)
    {
        bool bValid = true;
        for (int32 Index = 0; Index < Count; ++Index)
        {
            const bool bLoaded = LoadObject<UObject>(nullptr, Paths[Index]) != nullptr;
            bValid &= bLoaded;
            if (!bLoaded) UE_LOG(LogTemp, Error, TEXT("TAMER_PRESENTATION_BOOTSTRAP_PREVALIDATE_FAILED Path=%s"), Paths[Index]);
        }
        return bValid;
    };
    bAudioInputs = Validate(AudioAssets, UE_ARRAY_COUNT(AudioAssets));
    bUiInputs = Validate(UiAssets, UE_ARRAY_COUNT(UiAssets));
    bBlueprintInputs = Validate(BlueprintAssets, UE_ARRAY_COUNT(BlueprintAssets));
    return bAudioInputs && bUiInputs && bBlueprintInputs;
}
}

UTamerPresentationBootstrapCommandlet::UTamerPresentationBootstrapCommandlet()
{
    IsClient = false; IsEditor = true; IsServer = false; LogToConsole = true;
}

int32 UTamerPresentationBootstrapCommandlet::Main(const FString& Params)
{
    using namespace TamerPresentationBootstrap;
    bool bAudioInputs = false, bUiInputs = false, bBlueprintInputs = false;
    const bool bPrevalidated = PrevalidateInputs(bAudioInputs, bUiInputs, bBlueprintInputs);
    bool bGrassAmbientChanged = false, bFireAmbientChanged = false, bWaterAmbientChanged = false, bBossAmbientChanged = false;
    const bool bGrassAmbient = bPrevalidated && ConfigureAmbientCue(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_GrassAmbient"), TEXT("SC_Q01_GrassAmbient"), TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Birds_Loop_04.Ambient_Birds_Loop_04"), bGrassAmbientChanged);
    const bool bFireAmbient = bGrassAmbient && ConfigureAmbientCue(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_FireAmbient"), TEXT("SC_Q01_FireAmbient"), TEXT("/Game/Free_Sounds_Pack/wav/Fire_Burning_Loop_2.Fire_Burning_Loop_2"), bFireAmbientChanged);
    const bool bWaterAmbient = bFireAmbient && ConfigureAmbientCue(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_WaterAmbient"), TEXT("SC_Q01_WaterAmbient"), TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Water_Stream_Calm_3.Ambient_Water_Stream_Calm_3"), bWaterAmbientChanged);
    const bool bBossAmbient = bWaterAmbient && ConfigureAmbientCue(TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_BossAmbient"), TEXT("SC_Q01_BossAmbient"), TEXT("/Game/Free_Sounds_Pack/wav/Ambient_Rain_Moderate_Loop_1.Ambient_Rain_Moderate_Loop_1"), bBossAmbientChanged);
    bool bProfileChanged = false, bStyleChanged = false, bTrainerChanged = false, bLearningAIChanged = false;
    const bool bProfile = bBossAmbient && ConfigureProfile(bProfileChanged);
    const bool bStyle = bProfile && ConfigureStyle(bStyleChanged);
    const bool bTrainer = bProfile && ConfigureBlueprint(TEXT("/Game/Tamer/AI/Characters/BP_Trainer.BP_Trainer"), bTrainerChanged);
    const bool bLearningAI = bProfile && ConfigureBlueprint(TEXT("/Game/Tamer/AI/Characters/BP_LearningAI.BP_LearningAI"), bLearningAIChanged);
    UTamerAudioProfile* Profile = bLearningAI ? LoadObject<UTamerAudioProfile>(nullptr, TEXT("/Game/Tamer/Presentation/Audio/DA_Q01_AudioProfile.DA_Q01_AudioProfile")) : nullptr;
    UTamerPresentationStyle* Style = bLearningAI ? LoadObject<UTamerPresentationStyle>(nullptr, TEXT("/Game/Tamer/Presentation/UI/DA_Q01_PresentationStyle.DA_Q01_PresentationStyle")) : nullptr;
    const bool bReadyToSave = bAudioInputs && bUiInputs && bBlueprintInputs && bPrevalidated
        && bGrassAmbient && bFireAmbient && bWaterAmbient && bBossAmbient && bProfile && bStyle && bTrainer && bLearningAI && Profile && Style;
    const bool bSaved = bReadyToSave
        && SaveIfChanged(LoadObject<USoundCue>(nullptr, TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_GrassAmbient.SC_Q01_GrassAmbient")), bGrassAmbientChanged)
        && SaveIfChanged(LoadObject<USoundCue>(nullptr, TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_FireAmbient.SC_Q01_FireAmbient")), bFireAmbientChanged)
        && SaveIfChanged(LoadObject<USoundCue>(nullptr, TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_WaterAmbient.SC_Q01_WaterAmbient")), bWaterAmbientChanged)
        && SaveIfChanged(LoadObject<USoundCue>(nullptr, TEXT("/Game/Tamer/Presentation/Audio/SC_Q01_BossAmbient.SC_Q01_BossAmbient")), bBossAmbientChanged)
        && SaveIfChanged(Profile, bProfileChanged) && SaveIfChanged(Style, bStyleChanged)
        && SaveIfChanged(LoadObject<UBlueprint>(nullptr, TEXT("/Game/Tamer/AI/Characters/BP_Trainer.BP_Trainer")), bTrainerChanged)
        && SaveIfChanged(LoadObject<UBlueprint>(nullptr, TEXT("/Game/Tamer/AI/Characters/BP_LearningAI.BP_LearningAI")), bLearningAIChanged);
    const bool bValid = bPrevalidated && bGrassAmbient && bFireAmbient && bWaterAmbient && bBossAmbient && bProfile && bStyle && bTrainer && bLearningAI && bSaved;
    UE_LOG(LogTemp, Display, TEXT("TAMER_PRESENTATION_BOOTSTRAP_SUMMARY AudioInputs=%s UiInputs=%s BlueprintInputs=%s Prevalidated=%s GrassAmbient=%s FireAmbient=%s WaterAmbient=%s BossAmbient=%s AudioProfile=%s Style=%s Trainer=%s LearningAI=%s GrassAmbientChanged=%s FireAmbientChanged=%s WaterAmbientChanged=%s BossAmbientChanged=%s ProfileChanged=%s StyleChanged=%s TrainerChanged=%s LearningAIChanged=%s Saved=%s Valid=%s"), bAudioInputs ? TEXT("true") : TEXT("false"), bUiInputs ? TEXT("true") : TEXT("false"), bBlueprintInputs ? TEXT("true") : TEXT("false"), bPrevalidated ? TEXT("true") : TEXT("false"), bGrassAmbient ? TEXT("true") : TEXT("false"), bFireAmbient ? TEXT("true") : TEXT("false"), bWaterAmbient ? TEXT("true") : TEXT("false"), bBossAmbient ? TEXT("true") : TEXT("false"), bProfile ? TEXT("true") : TEXT("false"), bStyle ? TEXT("true") : TEXT("false"), bTrainer ? TEXT("true") : TEXT("false"), bLearningAI ? TEXT("true") : TEXT("false"), bGrassAmbientChanged ? TEXT("true") : TEXT("false"), bFireAmbientChanged ? TEXT("true") : TEXT("false"), bWaterAmbientChanged ? TEXT("true") : TEXT("false"), bBossAmbientChanged ? TEXT("true") : TEXT("false"), bProfileChanged ? TEXT("true") : TEXT("false"), bStyleChanged ? TEXT("true") : TEXT("false"), bTrainerChanged ? TEXT("true") : TEXT("false"), bLearningAIChanged ? TEXT("true") : TEXT("false"), bSaved ? TEXT("true") : TEXT("false"), bValid ? TEXT("true") : TEXT("false"));
    return bValid ? 0 : 1;
}
