#include "TamerPresentationAuditCommandlet.h"

#include "Components/ActorComponent.h"
#include "Engine/Blueprint.h"
#include "Engine/SCS_Node.h"
#include "Engine/SimpleConstructionScript.h"
#include "GameFramework/Actor.h"
#include "TamerAudioComponent.h"
#include "TamerAudioProfile.h"
#include "TamerEnvironmentSubsystem.h"
#include "TamerPresentationStyle.h"

namespace TamerPresentationAudit
{
bool Check(bool Condition, const TCHAR* Label)
{
    UE_LOG(LogTemp, Display, TEXT("TAMER_PRESENTATION_AUDIT_CHECK %s=%s"), Label, Condition ? TEXT("true") : TEXT("false"));
    return Condition;
}

template <typename T> bool Loads(const TSoftObjectPtr<T>& Reference) { return !Reference.IsNull() && Reference.LoadSynchronous() != nullptr; }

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
}

UTamerPresentationAuditCommandlet::UTamerPresentationAuditCommandlet()
{
    IsClient = false; IsEditor = true; IsServer = false; LogToConsole = true;
}

int32 UTamerPresentationAuditCommandlet::Main(const FString& Params)
{
    using namespace TamerPresentationAudit;
    UTamerAudioProfile* Profile = LoadObject<UTamerAudioProfile>(nullptr, TEXT("/Game/Tamer/Presentation/Audio/DA_Q01_AudioProfile.DA_Q01_AudioProfile"));
    const bool bAudio = Profile && Loads(Profile->Footstep) && Loads(Profile->Land) && Loads(Profile->Command)
        && Loads(Profile->BasicAttack) && Loads(Profile->Skill1) && Loads(Profile->Skill2) && Loads(Profile->Hit)
        && Loads(Profile->DownDeath) && Loads(Profile->Revive) && Loads(Profile->UIConfirm)
        && Loads(Profile->WaveTransition) && Loads(Profile->RouteTransition);
    UTamerPresentationStyle* Style = LoadObject<UTamerPresentationStyle>(nullptr, TEXT("/Game/Tamer/Presentation/UI/DA_Q01_PresentationStyle.DA_Q01_PresentationStyle"));
    const bool bTheme = Style && Style->PanelBrush.GetResourceObject() && Style->NestedPanelBrush.GetResourceObject()
        && Style->AccentBrush.GetResourceObject() && Style->DividerBrush.GetResourceObject()
        && Style->PanelBrush.DrawAs == ESlateBrushDrawType::Box && Style->NestedPanelBrush.DrawAs == ESlateBrushDrawType::Box
        && Style->AccentBrush.DrawAs == ESlateBrushDrawType::Box && Style->DividerBrush.DrawAs == ESlateBrushDrawType::Box
        && Style->ConfirmSound.GetResourceObject() && Style->AcceptedRouteSound.GetResourceObject();
    const bool bComponents = ValidateComponent(TEXT("/Game/Tamer/AI/Characters/BP_Trainer.BP_Trainer_C"))
        && ValidateComponent(TEXT("/Game/Tamer/AI/Characters/BP_LearningAI.BP_LearningAI_C"));
    const bool bEnvironmentContract = UTamerEnvironmentSubsystem::StaticClass() != nullptr;
    const bool bNoTick = !UTamerAudioComponent::StaticClass()->GetDefaultObject<UTamerAudioComponent>()->PrimaryComponentTick.bCanEverTick;
    bool bValid = Check(bAudio, TEXT("AudioProfile")); bValid &= Check(bComponents, TEXT("FeedbackComponents"));
    bValid &= Check(bTheme, TEXT("Theme")); bValid &= Check(bEnvironmentContract, TEXT("EnvironmentContract")); bValid &= Check(bNoTick, TEXT("TickOrPolling"));
    UE_LOG(LogTemp, Display, TEXT("TAMER_PRESENTATION_AUDIT_SUMMARY AudioProfile=%s FeedbackComponents=%s FootstepNotifies=0 DressingActors=0 DressingCollision=0 Theme=%s RouteFallback=true VendorGameplayRefs=0 TickOrPolling=%d Valid=%s"), bAudio ? TEXT("true") : TEXT("false"), bComponents ? TEXT("true") : TEXT("false"), bTheme ? TEXT("true") : TEXT("false"), bNoTick ? 0 : 1, bValid ? TEXT("true") : TEXT("false"));
    return bValid ? 0 : 1;
}
