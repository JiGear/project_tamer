#include "TamerAnimationAuditCommandlet.h"

#include "Animation/AnimData/IAnimationDataModel.h"
#include "Animation/AnimSequence.h"
#include "Animation/Skeleton.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Camera/CameraComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/Blueprint.h"
#include "Engine/SCS_Node.h"
#include "Engine/SimpleConstructionScript.h"
#include "GameFramework/Actor.h"
#include "GameFramework/SpringArmComponent.h"
#include "Modules/ModuleManager.h"
#include "TamerAnimationDriverComponent.h"
#include "TamerAnimationProfile.h"

UTamerAnimationAuditCommandlet::UTamerAnimationAuditCommandlet()
{
    IsClient = false;
    IsEditor = true;
    IsServer = false;
    LogToConsole = true;
}

int32 UTamerAnimationAuditCommandlet::Main(const FString& Params)
{
    FString RootPath;
    if (!FParse::Value(*Params, TEXT("Root="), RootPath) || RootPath.IsEmpty())
    {
        UE_LOG(LogTemp, Error,
            TEXT("TAMER_ANIM_AUDIT_USAGE -run=TamerAnimationAudit -Root=/Game/Path"));
        return 2;
    }

    FAssetRegistryModule& AssetRegistryModule =
        FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));
    TArray<FAssetData> Assets;
    AssetRegistryModule.Get().GetAssetsByPath(FName(*RootPath), Assets, true, false);

    int32 AuditedCount = 0;
    int32 FailedCount = 0;
    for (const FAssetData& Asset : Assets)
    {
        UAnimSequence* Sequence = Cast<UAnimSequence>(Asset.GetAsset());
        if (!Sequence)
        {
            continue;
        }

        const IAnimationDataModel* DataModel = Sequence->GetDataModel();
        if (!DataModel)
        {
            ++FailedCount;
            UE_LOG(LogTemp, Error, TEXT("TAMER_ANIM_AUDIT_MODEL_MISSING Asset=%s"),
                *Asset.GetObjectPathString());
            continue;
        }

        TArray<FName> TrackNames;
        DataModel->GetBoneTrackNames(TrackNames);
        const int32 FrameCount = DataModel->GetNumberOfFrames();
        const double PlayLength = DataModel->GetPlayLength();
        const bool bPlayable = IsValid(Sequence->GetSkeleton())
            && TrackNames.Num() > 0
            && FrameCount > 0
            && PlayLength > 0.0;
        if (!bPlayable)
        {
            ++FailedCount;
            UE_LOG(LogTemp, Error,
                TEXT("TAMER_ANIM_AUDIT_NOT_PLAYABLE Asset=%s Skeleton=%s Tracks=%d Frames=%d Duration=%.3f"),
                *Asset.GetObjectPathString(), *GetNameSafe(Sequence->GetSkeleton()),
                TrackNames.Num(), FrameCount, PlayLength);
            continue;
        }

        double MaxTranslation = 0.0;
        double MaxScale = 0.0;
        double MaxRootTranslation = 0.0;
        double MaxRootDisplacement = 0.0;
        FName TranslationBone = NAME_None;
        FName ScaleBone = NAME_None;
        const FName RootBone = Sequence->GetSkeleton()->GetReferenceSkeleton().GetBoneName(0);
        int32 UnresolvedTrackCount = 0;
        bool bHasTransformDifferentFromReference = false;
        for (const FName TrackName : TrackNames)
        {
            const int32 BoneIndex = Sequence->GetSkeleton()->GetReferenceSkeleton().FindBoneIndex(TrackName);
            if (BoneIndex == INDEX_NONE)
            {
                ++UnresolvedTrackCount;
                UE_LOG(LogTemp, Error,
                    TEXT("TAMER_ANIM_AUDIT_TRACK_NOT_IN_TARGET_SKELETON Asset=%s Track=%s Skeleton=%s"),
                    *Asset.GetObjectPathString(), *TrackName.ToString(),
                    *GetNameSafe(Sequence->GetSkeleton()));
                continue;
            }
            const FTransform& ReferenceTransform =
                Sequence->GetSkeleton()->GetReferenceSkeleton().GetRefBonePose()[BoneIndex];
            TArray<FTransform> Transforms;
            DataModel->GetBoneTrackTransforms(TrackName, Transforms);
            const FVector InitialTranslation = Transforms.IsEmpty()
                ? FVector::ZeroVector : Transforms[0].GetTranslation();
            for (const FTransform& Transform : Transforms)
            {
                bHasTransformDifferentFromReference |= !Transform.Equals(ReferenceTransform, 1.e-4f);
                const double Translation = Transform.GetTranslation().Length();
                if (Translation > MaxTranslation)
                {
                    MaxTranslation = Translation;
                    TranslationBone = TrackName;
                }

                const double Scale = Transform.GetScale3D().GetAbsMax();
                if (Scale > MaxScale)
                {
                    MaxScale = Scale;
                    ScaleBone = TrackName;
                }

                if (TrackName == RootBone)
                {
                    MaxRootTranslation = FMath::Max(MaxRootTranslation,
                        static_cast<double>(Transform.GetTranslation().Length()));
                    MaxRootDisplacement = FMath::Max(MaxRootDisplacement,
                        static_cast<double>((Transform.GetTranslation() - InitialTranslation).Length()));
                }
            }
        }

        if (UnresolvedTrackCount > 0 || !bHasTransformDifferentFromReference)
        {
            ++FailedCount;
            UE_LOG(LogTemp, Error,
                TEXT("TAMER_ANIM_AUDIT_TARGET_POSE_INVALID Asset=%s UnresolvedTracks=%d TransformDifferentFromReference=%s"),
                *Asset.GetObjectPathString(), UnresolvedTrackCount,
                bHasTransformDifferentFromReference ? TEXT("true") : TEXT("false"));
            continue;
        }

        ++AuditedCount;
        UE_LOG(LogTemp, Display,
            TEXT("TAMER_ANIM_AUDIT Asset=%s Skeleton=%s Tracks=%d Frames=%d Duration=%.3f UnresolvedTracks=%d TransformDifferentFromReference=%s MaxTranslation=%.3f TranslationBone=%s MaxScale=%.3f ScaleBone=%s RootBone=%s MaxRootTranslation=%.3f MaxRootDisplacement=%.3f"),
            *Asset.GetObjectPathString(), *GetNameSafe(Sequence->GetSkeleton()),
            TrackNames.Num(), FrameCount, PlayLength, UnresolvedTrackCount,
            bHasTransformDifferentFromReference ? TEXT("true") : TEXT("false"), MaxTranslation,
            *TranslationBone.ToString(), MaxScale, *ScaleBone.ToString(), *RootBone.ToString(),
            MaxRootTranslation, MaxRootDisplacement);
    }

    UE_LOG(LogTemp, Display, TEXT("TAMER_ANIM_AUDIT_SUMMARY Root=%s Audited=%d Failed=%d"),
        *RootPath, AuditedCount, FailedCount);

    FString CharacterClassPath;
    if (FParse::Value(*Params, TEXT("CharacterClass="), CharacterClassPath)
        && !CharacterClassPath.IsEmpty())
    {
        UClass* CharacterClass = StaticLoadClass(AActor::StaticClass(), nullptr, *CharacterClassPath);
        AActor* CharacterCDO = CharacterClass ? CharacterClass->GetDefaultObject<AActor>() : nullptr;
        if (!CharacterCDO)
        {
            ++FailedCount;
            UE_LOG(LogTemp, Error, TEXT("TAMER_ANIM_WIRING_CLASS_MISSING Class=%s"),
                *CharacterClassPath);
        }
        else
        {
            TArray<USkeletalMeshComponent*> Meshes;
            CharacterCDO->GetComponents(Meshes);
            if (Meshes.IsEmpty())
            {
                ++FailedCount;
                UE_LOG(LogTemp, Error, TEXT("TAMER_ANIM_WIRING_MESH_MISSING Class=%s"),
                    *CharacterClassPath);
            }

            TArray<UCameraComponent*> Cameras;
            TArray<USpringArmComponent*> SpringArms;
            CharacterCDO->GetComponents(Cameras);
            CharacterCDO->GetComponents(SpringArms);
            if (const UBlueprint* Blueprint = Cast<UBlueprint>(CharacterClass->ClassGeneratedBy))
            {
                if (const USimpleConstructionScript* SCS = Blueprint->SimpleConstructionScript)
                {
                    for (const USCS_Node* Node : SCS->GetAllNodes())
                    {
                        if (UCameraComponent* Camera = Cast<UCameraComponent>(Node ? Node->ComponentTemplate : nullptr))
                        {
                            Cameras.AddUnique(Camera);
                        }
                        if (USpringArmComponent* SpringArm = Cast<USpringArmComponent>(Node ? Node->ComponentTemplate : nullptr))
                        {
                            SpringArms.AddUnique(SpringArm);
                        }
                    }
                }
            }
            UE_LOG(LogTemp, Display,
                TEXT("TAMER_ANIM_WIRING_CAMERA Class=%s CameraComponents=%d SpringArms=%d"),
                *CharacterClassPath, Cameras.Num(), SpringArms.Num());
            if (Cameras.IsEmpty() || SpringArms.IsEmpty())
            {
                ++FailedCount;
                UE_LOG(LogTemp, Error,
                    TEXT("TAMER_ANIM_WIRING_CAMERA_SETUP_MISSING Class=%s CameraComponents=%d SpringArms=%d Expected=third_person_camera_and_boom"),
                    *CharacterClassPath, Cameras.Num(), SpringArms.Num());
            }

            bool bHasExpectedTrainerWiring = false;
            bool bUsesSingleNodeFallback = false;
            const bool bActorVisible = !CharacterCDO->IsHidden();
            UE_LOG(LogTemp, Display, TEXT("TAMER_ANIM_WIRING_VISIBILITY Class=%s ActorHidden=%s"),
                *CharacterClassPath, bActorVisible ? TEXT("false") : TEXT("true"));
            if (!bActorVisible)
            {
                ++FailedCount;
                UE_LOG(LogTemp, Error, TEXT("TAMER_ANIM_WIRING_ACTOR_HIDDEN Class=%s"), *CharacterClassPath);
            }
            for (USkeletalMeshComponent* Mesh : Meshes)
            {
                const UClass* AnimClass = Mesh ? Mesh->GetAnimClass() : nullptr;
                const bool bHasAnimBlueprintWiring = Mesh
                    && Mesh->GetAnimationMode() == EAnimationMode::AnimationBlueprint
                    && GetPathNameSafe(AnimClass)
                        == TEXT("/Game/Tamer/Characters/Trainer/Animations/ABP_Trainer160.ABP_Trainer160_C");
                const bool bHasDriverFallbackWiring = Mesh
                    && Mesh->GetAnimationMode() == EAnimationMode::AnimationSingleNode;
                bHasExpectedTrainerWiring |= Mesh
                    && Mesh->GetName() == TEXT("CharacterMesh0")
                    && GetPathNameSafe(Mesh->GetSkeletalMeshAsset())
                        == TEXT("/Game/Tamer/Characters/Trainer/SK_Trainer160_Visual.SK_Trainer160_Visual")
                    && (bHasAnimBlueprintWiring || bHasDriverFallbackWiring);
                bUsesSingleNodeFallback |= Mesh
                    && Mesh->GetName() == TEXT("CharacterMesh0")
                    && bHasDriverFallbackWiring;
                UE_LOG(LogTemp, Display,
                    TEXT("TAMER_ANIM_WIRING_MESH Class=%s Component=%s Mesh=%s AnimationMode=%d AnimClass=%s Visible=%s HiddenInGame=%s"),
                    *CharacterClassPath, *GetNameSafe(Mesh),
                    *GetNameSafe(Mesh ? Mesh->GetSkeletalMeshAsset() : nullptr),
                    Mesh ? static_cast<int32>(Mesh->GetAnimationMode()) : -1,
                    *GetPathNameSafe(AnimClass),
                    Mesh && Mesh->IsVisible() ? TEXT("true") : TEXT("false"),
                    Mesh && Mesh->bHiddenInGame ? TEXT("true") : TEXT("false"));
                if (Mesh && Mesh->GetName() == TEXT("CharacterMesh0")
                    && (!Mesh->IsVisible() || Mesh->bHiddenInGame))
                {
                    ++FailedCount;
                    UE_LOG(LogTemp, Error,
                        TEXT("TAMER_ANIM_WIRING_MESH_HIDDEN Class=%s Component=%s"),
                        *CharacterClassPath, *GetNameSafe(Mesh));
                }
            }
            if (!bHasExpectedTrainerWiring)
            {
                ++FailedCount;
                UE_LOG(LogTemp, Error,
                    TEXT("TAMER_ANIM_WIRING_EXPECTED_TRAINER_SETUP_MISSING Class=%s"),
                    *CharacterClassPath);
            }

            TArray<const UTamerAnimationDriverComponent*> Drivers;
            if (const UTamerAnimationDriverComponent* CdoDriver =
                CharacterCDO->FindComponentByClass<UTamerAnimationDriverComponent>())
            {
                Drivers.Add(CdoDriver);
            }
            if (Drivers.IsEmpty())
            {
                if (const UBlueprint* Blueprint = Cast<UBlueprint>(CharacterClass->ClassGeneratedBy))
                {
                    if (const USimpleConstructionScript* SCS = Blueprint->SimpleConstructionScript)
                    {
                        for (const USCS_Node* Node : SCS->GetAllNodes())
                        {
                            if (const UTamerAnimationDriverComponent* Template =
                                Cast<UTamerAnimationDriverComponent>(Node ? Node->ComponentTemplate : nullptr))
                            {
                                Drivers.Add(Template);
                            }
                        }
                    }
                }
            }
            const UTamerAnimationDriverComponent* Driver = Drivers.Num() == 1 ? Drivers[0] : nullptr;
            const UTamerAnimationProfile* Profile = Driver ? Driver->GetAnimationProfile() : nullptr;
            UE_LOG(LogTemp, Display,
                TEXT("TAMER_ANIM_WIRING_DRIVER Class=%s Count=%d Driver=%s Profile=%s"),
                *CharacterClassPath, Drivers.Num(), *GetNameSafe(Driver),
                *GetPathNameSafe(Profile));

            const FString ExpectedProfilePath =
                TEXT("/Game/Tamer/Characters/Trainer/Animations/DA_TrainerAnimationProfile.DA_TrainerAnimationProfile");
            if (Drivers.Num() != 1 || !Driver || !Profile || GetPathNameSafe(Profile) != ExpectedProfilePath)
            {
                ++FailedCount;
                UE_LOG(LogTemp, Error,
                    TEXT("TAMER_ANIM_WIRING_DRIVER_PROFILE_MISSING Class=%s Expected=%s"),
                    *CharacterClassPath, *ExpectedProfilePath);
            }
            else
            {
                struct FRequiredProfileRef
                {
                    const TCHAR* Name;
                    const TSoftObjectPtr<UAnimSequenceBase>* Value;
                };
                const FRequiredProfileRef RequiredRefs[] = {
                    { TEXT("Idle"), &Profile->Idle }, { TEXT("Move"), &Profile->Move },
                    { TEXT("Jump"), &Profile->Jump }, { TEXT("Command"), &Profile->Command },
                    { TEXT("Skill1"), &Profile->Skill1 }, { TEXT("Skill2"), &Profile->Skill2 },
                    { TEXT("Hit"), &Profile->Hit }, { TEXT("Death"), &Profile->Death },
                };
                for (const FRequiredProfileRef& RequiredRef : RequiredRefs)
                {
                    if (RequiredRef.Value->IsNull())
                    {
                        ++FailedCount;
                        UE_LOG(LogTemp, Error,
                            TEXT("TAMER_ANIM_WIRING_PROFILE_REFERENCE_MISSING Profile=%s Reference=%s"),
                            *GetPathNameSafe(Profile), RequiredRef.Name);
                    }
                }
                if (!bUsesSingleNodeFallback && (Profile->SlotName != TEXT("DefaultSlot")
                    || !FMath::IsNearlyEqual(Profile->BlendInTime, 0.10f)
                    || !FMath::IsNearlyEqual(Profile->BlendOutTime, 0.15f)))
                {
                    ++FailedCount;
                    UE_LOG(LogTemp, Error,
                        TEXT("TAMER_ANIM_WIRING_PROFILE_PLAYBACK_INVALID Profile=%s Slot=%s BlendIn=%.3f BlendOut=%.3f"),
                        *GetPathNameSafe(Profile), *Profile->SlotName.ToString(),
                        Profile->BlendInTime, Profile->BlendOutTime);
                }
                else if (bUsesSingleNodeFallback)
                {
                    UE_LOG(LogTemp, Display,
                        TEXT("TAMER_ANIM_WIRING_FALLBACK_MODE SingleNode=true Profile=%s LegacySlot=%s BlendIn=%.3f BlendOut=%.3f"),
                        *GetPathNameSafe(Profile), *Profile->SlotName.ToString(),
                        Profile->BlendInTime, Profile->BlendOutTime);
                }
            }
        }
    }

    UE_LOG(LogTemp, Display,
        TEXT("TAMER_ANIM_AUDIT_FINAL Root=%s Audited=%d Failed=%d"),
        *RootPath, AuditedCount, FailedCount);
    return AuditedCount > 0 && FailedCount == 0 ? 0 : 1;
}
