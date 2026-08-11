#pragma once

#include "Subsystems/GameInstanceSubsystem.h"
#include "TamerRunTypes.h"
#include "TamerRunSubsystem.generated.h"

class UWorld;
class UTamerPresentationStyle;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTamerRunStateChanged, const FTamerRunState&, State);

UCLASS(BlueprintType)
class TAMERRUNTIME_API UTamerRunSubsystem final : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    /** Runtime default only; project cooking must retain this asset through its AlwaysCook strategy. */
    static const FSoftObjectPath& GetDefaultPresentationStylePath();

    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    UPROPERTY(BlueprintAssignable, Category="Tamer|Run")
    FTamerRunStateChanged OnRunStateChanged;

    UFUNCTION(BlueprintCallable, Category="Tamer|Run")
    void StartPrototypeRun(int32 RequestedSeed = 1337);

    UFUNCTION(BlueprintPure, Category="Tamer|Run")
    FTamerRunState GetRunState() const { return RunState; }

    UFUNCTION(BlueprintPure, Category="Tamer|Run")
    TArray<FTamerRunMapNode> GetReachableNodes() const;

    UFUNCTION(BlueprintPure, Category="Tamer|Run")
    TArray<FTamerRunMapNode> GetAllMapNodes() const;

    UFUNCTION(BlueprintPure, Category="Tamer|Run")
    bool GetNode(FName NodeId, FTamerRunMapNode& OutNode) const;

    UFUNCTION(BlueprintPure, Category="Tamer|Run")
    bool GetMonster(FName MonsterId, FTamerPrototypeMonster& OutMonster) const;

    UFUNCTION(BlueprintPure, Category="Tamer|Run")
    int32 GetMonsterCatalogSize() const { return Monsters.Num(); }

    UFUNCTION(BlueprintPure, Category="Tamer|Run")
    bool GetCurrentEvent(FTamerRunEventDefinition& OutEvent) const;

    UFUNCTION(BlueprintCallable, Category="Tamer|Run")
    FTamerRunResolution SelectReachableNode(FName NodeId);

    UFUNCTION(BlueprintCallable, Category="Tamer|Run")
    FTamerRunResolution ResolveCurrentEvent(FName ChoiceId);

    UFUNCTION(BlueprintCallable, Category="Tamer|Run")
    FTamerRunResolution CompleteCurrentEncounter(bool bVictory);

    UFUNCTION(BlueprintCallable, Category="Tamer|Run")
    FName ClaimNextEncounterMonsterId();

    void RefreshRunScreen();

private:
    void BuildPrototypeCatalog();
    void BuildPrototypeMap();
    void BuildPrototypeEvents();
    void ResolveNodeAndAdvance();
    void BroadcastState();
    void DismissRunScreen(bool bRestoreOwnedInput);
    void HandleWorldCleanup(UWorld* World, bool bSessionEnded, bool bCleanupResources);
    void HandlePostLoadMap(UWorld* LoadedWorld);

    UPROPERTY(Transient)
    TObjectPtr<class UTamerRunScreen> RunScreen;

    UPROPERTY(Transient)
    FTamerRunState RunState;

    UPROPERTY(Transient)
    TMap<FName, FTamerRunMapNode> Nodes;

    UPROPERTY(Transient)
    TMap<FName, FTamerPrototypeMonster> Monsters;

    UPROPERTY(Transient)
    TMap<FName, FTamerRunEventDefinition> Events;

    TMap<FName, TArray<FName>> ZoneMonsterIds;

    int32 CurrentEncounterAssignmentIndex = 0;

    FDelegateHandle WorldCleanupHandle;
    FDelegateHandle PostLoadMapHandle;
    TWeakObjectPtr<class APlayerController> InputOwner;
    // This retains the configured runtime path; it does not replace the project's AlwaysCook policy.
    UPROPERTY(EditDefaultsOnly, AssetRegistrySearchable, Category="Tamer|Presentation")
    TSoftObjectPtr<UTamerPresentationStyle> PresentationStyleAsset;
    bool bOwnedPause = false;
    bool bOwnedCursor = false;
    bool bOwnedInputMode = false;
};
