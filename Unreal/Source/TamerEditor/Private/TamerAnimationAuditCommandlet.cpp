#include "TamerAnimationAuditCommandlet.h"

#include "Animation/AnimData/IAnimationDataModel.h"
#include "Animation/AnimSequence.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Modules/ModuleManager.h"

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
            TEXT("TAMER_ANIM_AUDIT Asset=%s Tracks=%d MaxTranslation=%.3f TranslationBone=%s MaxScale=%.3f ScaleBone=%s"),
            *Asset.GetObjectPathString(), TrackNames.Num(), MaxTranslation,
            *TranslationBone.ToString(), MaxScale, *ScaleBone.ToString());
    }

    UE_LOG(LogTemp, Display, TEXT("TAMER_ANIM_AUDIT_SUMMARY Root=%s Audited=%d Failed=%d"),
        *RootPath, AuditedCount, FailedCount);
    return AuditedCount > 0 && FailedCount == 0 ? 0 : 1;
}
