#include "TamerRunDataImportCommandlet.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Engine/DataTable.h"
#include "Misc/FileHelper.h"
#include "Misc/PackageName.h"
#include "Misc/Paths.h"
#include "TamerRunTypes.h"
#include "UObject/SavePackage.h"

namespace
{
bool ImportTable(
    const TCHAR* CsvRelativePath,
    const TCHAR* PackageName,
    const TCHAR* AssetName,
    UScriptStruct* RowStruct,
    int32 ExpectedRows)
{
    const FString CsvPath = FPaths::ConvertRelativePathToFull(
        FPaths::ProjectDir() / CsvRelativePath);
    FString Csv;
    if (!FFileHelper::LoadFileToString(Csv, *CsvPath))
    {
        UE_LOG(LogTemp, Error, TEXT("TAMER_RUN_DATA_IMPORT_FAILED File=%s Reason=Read"), *CsvPath);
        return false;
    }

    const FString ObjectPath = FString::Printf(TEXT("%s.%s"), PackageName, AssetName);
    UDataTable* Table = LoadObject<UDataTable>(nullptr, *ObjectPath);
    const bool bNewAsset = !Table;
    UPackage* Package = Table ? Table->GetPackage() : CreatePackage(PackageName);
    if (!Table)
    {
        Table = NewObject<UDataTable>(Package, AssetName, RF_Public | RF_Standalone);
    }
    Table->RowStruct = RowStruct;
    Table->EmptyTable();
    const TArray<FString> Problems = Table->CreateTableFromCSVString(Csv);
    for (const FString& Problem : Problems)
    {
        UE_LOG(LogTemp, Error, TEXT("TAMER_RUN_DATA_IMPORT_PROBLEM Asset=%s Detail=%s"), AssetName, *Problem);
    }
    if (!Problems.IsEmpty() || Table->GetRowMap().Num() != ExpectedRows)
    {
        UE_LOG(LogTemp, Error,
            TEXT("TAMER_RUN_DATA_IMPORT_FAILED Asset=%s Expected=%d Actual=%d"),
            AssetName,
            ExpectedRows,
            Table->GetRowMap().Num());
        return false;
    }

    if (bNewAsset)
    {
        FAssetRegistryModule::AssetCreated(Table);
    }
    Package->MarkPackageDirty();
    const FString Filename = FPackageName::LongPackageNameToFilename(
        PackageName,
        FPackageName::GetAssetPackageExtension());
    FSavePackageArgs SaveArgs;
    SaveArgs.TopLevelFlags = RF_Public | RF_Standalone;
    SaveArgs.SaveFlags = SAVE_NoError;
    const bool bSaved = UPackage::SavePackage(Package, Table, *Filename, SaveArgs);
    UE_LOG(LogTemp, Display,
        TEXT("TAMER_RUN_DATA_IMPORT Asset=%s Rows=%d Saved=%s"),
        AssetName,
        Table->GetRowMap().Num(),
        bSaved ? TEXT("true") : TEXT("false"));
    return bSaved;
}
}

UTamerRunDataImportCommandlet::UTamerRunDataImportCommandlet()
{
    IsClient = false;
    IsEditor = true;
    IsServer = false;
    LogToConsole = true;
}

int32 UTamerRunDataImportCommandlet::Main(const FString& Params)
{
    const bool bMonsters = ImportTable(
        TEXT("../docs/data/DT_Monster.csv"),
        TEXT("/Game/Tamer/Run/Data/DT_R1MonsterNative"),
        TEXT("DT_R1MonsterNative"),
        FTamerPrototypeMonster::StaticStruct(),
        30);
    const bool bZones = ImportTable(
        TEXT("../docs/data/DT_Zone.csv"),
        TEXT("/Game/Tamer/Run/Data/DT_R1ZoneNative"),
        TEXT("DT_R1ZoneNative"),
        FTamerPrototypeZone::StaticStruct(),
        5);
    UE_LOG(LogTemp, Display,
        TEXT("TAMER_RUN_DATA_IMPORT_SUMMARY Valid=%s Monster=30 Zone=5"),
        bMonsters && bZones ? TEXT("true") : TEXT("false"));
    return bMonsters && bZones ? 0 : 1;
}
