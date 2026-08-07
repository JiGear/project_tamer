#include "TamerPresentationBootstrapCommandlet.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Engine/Blueprint.h"
#include "Engine/SCS_Node.h"
#include "Engine/SimpleConstructionScript.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Misc/PackageName.h"
#include "Sound/SoundBase.h"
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
T* FindOrCreate(const TCHAR* PackageName, const TCHAR* AssetName)
{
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
    return Created;
}

void SetBoxBrush(FSlateBrush& Brush, UObject* Texture)
{
    Brush.SetResourceObject(Texture);
    Brush.DrawAs = ESlateBrushDrawType::Box;
    Brush.Margin = FMargin(0.12f);
}

bool ConfigureProfile()
{
    UTamerAudioProfile* Profile = FindOrCreate<UTamerAudioProfile>(
        TEXT("/Game/Tamer/Presentation/Audio/DA_Q01_AudioProfile"), TEXT("DA_Q01_AudioProfile"));
    const USoundBase* Footstep = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Wood_Move_2-1_Cue.Wood_Move_2-1_Cue"), TEXT("Footstep"));
    const USoundBase* Land = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Rock_Impact_11_Cue.Rock_Impact_11_Cue"), TEXT("Land"));
    const USoundBase* Interface = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Interface_1-1_Cue.Interface_1-1_Cue"), TEXT("Interface"));
    const USoundBase* Attack = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Whoosh_1-1_Cue.Whoosh_1-1_Cue"), TEXT("BasicAttack"));
    const USoundBase* Skill1 = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Whoosh_4-1_Cue.Whoosh_4-1_Cue"), TEXT("Skill1"));
    const USoundBase* Skill2 = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Fire_Whoosh_2-15_Cue.Fire_Whoosh_2-15_Cue"), TEXT("Skill2"));
    const USoundBase* Hit = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Hit_Generic_2-1_Cue.Hit_Generic_2-1_Cue"), TEXT("Hit"));
    const USoundBase* Creature = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Creature_1-21_Cue.Creature_1-21_Cue"), TEXT("Creature"));
    const USoundBase* Route = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Magical_Interface_5-1_Cue.Magical_Interface_5-1_Cue"), TEXT("RouteTransition"));
    if (!Profile || !Footstep || !Land || !Interface || !Attack || !Skill1 || !Skill2 || !Hit || !Creature || !Route) return false;
    Profile->Footstep = const_cast<USoundBase*>(Footstep); Profile->Land = const_cast<USoundBase*>(Land);
    Profile->Command = const_cast<USoundBase*>(Interface); Profile->UIConfirm = const_cast<USoundBase*>(Interface);
    Profile->BasicAttack = const_cast<USoundBase*>(Attack); Profile->Skill1 = const_cast<USoundBase*>(Skill1);
    Profile->Skill2 = const_cast<USoundBase*>(Skill2); Profile->Hit = const_cast<USoundBase*>(Hit);
    Profile->DownDeath = const_cast<USoundBase*>(Creature); Profile->Revive = const_cast<USoundBase*>(Route);
    Profile->WaveTransition = const_cast<USoundBase*>(Creature); Profile->RouteTransition = const_cast<USoundBase*>(Route);
    return true;
}

bool ConfigureStyle()
{
    UTamerPresentationStyle* Style = FindOrCreate<UTamerPresentationStyle>(
        TEXT("/Game/Tamer/Presentation/UI/DA_Q01_PresentationStyle"), TEXT("DA_Q01_PresentationStyle"));
    UObject* Panel = LoadRequired<UObject>(TEXT("/Game/Tamer/UI/PNG/Default/Panel/panel-000.panel-000"), TEXT("PanelTexture"));
    UObject* Nested = LoadRequired<UObject>(TEXT("/Game/Tamer/UI/PNG/Default/Transparent_center/panel-transparent-center-000.panel-transparent-center-000"), TEXT("NestedTexture"));
    UObject* Accent = LoadRequired<UObject>(TEXT("/Game/Tamer/UI/PNG/Double/Border/panel-border-000.panel-border-000"), TEXT("AccentTexture"));
    UObject* Divider = LoadRequired<UObject>(TEXT("/Game/Tamer/UI/PNG/Default/Divider/divider-000.divider-000"), TEXT("DividerTexture"));
    USoundBase* Interface = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Interface_1-1_Cue.Interface_1-1_Cue"), TEXT("StyleConfirm"));
    USoundBase* Route = LoadRequired<USoundBase>(TEXT("/Game/Free_Sounds_Pack/cue/Magical_Interface_5-1_Cue.Magical_Interface_5-1_Cue"), TEXT("StyleRoute"));
    if (!Style || !Panel || !Nested || !Accent || !Divider || !Interface || !Route) return false;
    SetBoxBrush(Style->PanelBrush, Panel); SetBoxBrush(Style->NestedPanelBrush, Nested);
    SetBoxBrush(Style->AccentBrush, Accent); SetBoxBrush(Style->DividerBrush, Divider);
    SetBoxBrush(Style->ReachableNodeBrush, Accent); SetBoxBrush(Style->LockedNodeBrush, Nested); SetBoxBrush(Style->ResolvedNodeBrush, Panel);
    Style->HoverSound.SetResourceObject(Interface); Style->ConfirmSound.SetResourceObject(Interface); Style->AcceptedRouteSound.SetResourceObject(Route);
    return true;
}

bool ConfigureBlueprint(const TCHAR* BlueprintPath)
{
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
    for (int32 Index = AudioNodes.Num() - 1; Index > 0; --Index) Blueprint->SimpleConstructionScript->RemoveNode(AudioNodes[Index]);
    if (AudioNodes.IsEmpty()) Blueprint->SimpleConstructionScript->AddNode(AudioNode);
    UTamerAudioComponent* Template = Cast<UTamerAudioComponent>(AudioNode->ComponentTemplate);
    if (!Template || !Template->SetAudioProfile(Profile)) return false;
    FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(Blueprint);
    FKismetEditorUtilities::CompileBlueprint(Blueprint);
    return Blueprint->Status != BS_Error;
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
    const bool bProfile = bPrevalidated && ConfigureProfile();
    const bool bStyle = bProfile && ConfigureStyle();
    const bool bTrainer = bProfile && ConfigureBlueprint(TEXT("/Game/Tamer/AI/Characters/BP_Trainer.BP_Trainer"));
    const bool bLearningAI = bProfile && ConfigureBlueprint(TEXT("/Game/Tamer/AI/Characters/BP_LearningAI.BP_LearningAI"));
    UTamerAudioProfile* Profile = bLearningAI ? LoadObject<UTamerAudioProfile>(nullptr, TEXT("/Game/Tamer/Presentation/Audio/DA_Q01_AudioProfile.DA_Q01_AudioProfile")) : nullptr;
    UTamerPresentationStyle* Style = bLearningAI ? LoadObject<UTamerPresentationStyle>(nullptr, TEXT("/Game/Tamer/Presentation/UI/DA_Q01_PresentationStyle.DA_Q01_PresentationStyle")) : nullptr;
    const bool bReadyToSave = bAudioInputs && bUiInputs && bBlueprintInputs && bPrevalidated
        && bProfile && bStyle && bTrainer && bLearningAI && Profile && Style;
    const bool bSaved = bReadyToSave && SaveObjectAsset(Profile) && SaveObjectAsset(Style)
        && SaveObjectAsset(LoadObject<UBlueprint>(nullptr, TEXT("/Game/Tamer/AI/Characters/BP_Trainer.BP_Trainer")))
        && SaveObjectAsset(LoadObject<UBlueprint>(nullptr, TEXT("/Game/Tamer/AI/Characters/BP_LearningAI.BP_LearningAI")));
    const bool bValid = bPrevalidated && bProfile && bStyle && bTrainer && bLearningAI && bSaved;
    UE_LOG(LogTemp, Display, TEXT("TAMER_PRESENTATION_BOOTSTRAP_SUMMARY AudioInputs=%s UiInputs=%s BlueprintInputs=%s Prevalidated=%s AudioProfile=%s Style=%s Trainer=%s LearningAI=%s Saved=%s Valid=%s"), bAudioInputs ? TEXT("true") : TEXT("false"), bUiInputs ? TEXT("true") : TEXT("false"), bBlueprintInputs ? TEXT("true") : TEXT("false"), bPrevalidated ? TEXT("true") : TEXT("false"), bProfile ? TEXT("true") : TEXT("false"), bStyle ? TEXT("true") : TEXT("false"), bTrainer ? TEXT("true") : TEXT("false"), bLearningAI ? TEXT("true") : TEXT("false"), bSaved ? TEXT("true") : TEXT("false"), bValid ? TEXT("true") : TEXT("false"));
    return bValid ? 0 : 1;
}
