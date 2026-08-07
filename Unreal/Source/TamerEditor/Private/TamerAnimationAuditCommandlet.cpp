#include "TamerAnimationAuditCommandlet.h"

#include "Animation/AnimData/IAnimationDataModel.h"
#include "Animation/AnimSequence.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Actor.h"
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
        FName TranslationBone = NAME_None;
        FName ScaleBone = NAME_None;
        for (const FName TrackName : TrackNames)
        {
            TArray<FTransform> Transforms;
            DataModel->GetBoneTrackTransforms(TrackName, Transforms);
            for (const FTransform& Transform : Transforms)
            {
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
            }
        }

        ++AuditedCount;
        UE_LOG(LogTemp, Display,
            TEXT("TAMER_ANIM_AUDIT Asset=%s Skeleton=%s Tracks=%d Frames=%d Duration=%.3f MaxTranslation=%.3f TranslationBone=%s MaxScale=%.3f ScaleBone=%s"),
            *Asset.GetObjectPathString(), *GetNameSafe(Sequence->GetSkeleton()),
            TrackNames.Num(), FrameCount, PlayLength, MaxTranslation,
            *TranslationBone.ToString(), MaxScale, *ScaleBone.ToString());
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

            bool bHasExpectedTrainerWiring = false;
            for (USkeletalMeshComponent* Mesh : Meshes)
            {
                const UClass* AnimClass = Mesh ? Mesh->GetAnimClass() : nullptr;
                bHasExpectedTrainerWiring |= Mesh
                    && Mesh->GetName() == TEXT("CharacterMesh0")
                    && GetPathNameSafe(Mesh->GetSkeletalMeshAsset())
                        == TEXT("/Game/Tamer/Characters/Trainer/SK_Trainer160_Visual.SK_Trainer160_Visual")
                    && Mesh->GetAnimationMode() == EAnimationMode::AnimationBlueprint
                    && GetPathNameSafe(AnimClass)
                        == TEXT("/Game/Tamer/Characters/Trainer/Animations/ABP_Trainer160.ABP_Trainer160_C");
                UE_LOG(LogTemp, Display,
                    TEXT("TAMER_ANIM_WIRING_MESH Class=%s Component=%s Mesh=%s AnimationMode=%d AnimClass=%s"),
                    *CharacterClassPath, *GetNameSafe(Mesh),
                    *GetNameSafe(Mesh ? Mesh->GetSkeletalMeshAsset() : nullptr),
                    Mesh ? static_cast<int32>(Mesh->GetAnimationMode()) : -1,
                    *GetPathNameSafe(AnimClass));
            }
            if (!bHasExpectedTrainerWiring)
            {
                ++FailedCount;
                UE_LOG(LogTemp, Error,
                    TEXT("TAMER_ANIM_WIRING_EXPECTED_TRAINER_SETUP_MISSING Class=%s"),
                    *CharacterClassPath);
            }

            const UTamerAnimationDriverComponent* Driver =
                CharacterCDO->FindComponentByClass<UTamerAnimationDriverComponent>();
            UE_LOG(LogTemp, Display,
                TEXT("TAMER_ANIM_WIRING_DRIVER Class=%s Driver=%s Profile=%s"),
                *CharacterClassPath, *GetNameSafe(Driver),
                *GetPathNameSafe(Driver ? Driver->GetAnimationProfile() : nullptr));
        }
    }

    UE_LOG(LogTemp, Display,
        TEXT("TAMER_ANIM_AUDIT_FINAL Root=%s Audited=%d Failed=%d"),
        *RootPath, AuditedCount, FailedCount);
    return AuditedCount > 0 && FailedCount == 0 ? 0 : 1;
}
