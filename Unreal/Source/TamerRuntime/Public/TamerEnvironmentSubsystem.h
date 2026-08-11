#pragma once

#include "Subsystems/WorldSubsystem.h"
#include "TamerRunTypes.h"
#include "TamerEnvironmentSubsystem.generated.h"

class AActor;
class UAudioComponent;
class UNiagaraComponent;
class UNiagaraSystem;
class UPostProcessComponent;
class UStaticMeshComponent;
class UStaticMesh;
class UTamerRunSubsystem;
class UTexture;

/** Native-only, runtime dressing for the Episode 1 lab. It never changes the map package. */
UCLASS()
class TAMERRUNTIME_API UTamerEnvironmentSubsystem final : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    UTamerEnvironmentSubsystem();

    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void OnWorldBeginPlay(UWorld& InWorld) override;
    virtual void Deinitialize() override;

    UFUNCTION(BlueprintPure, Category="Tamer|Environment")
    bool IsEpisodeOneDressingActive() const;

    UFUNCTION(BlueprintPure, Category="Tamer|Environment")
    FName GetCachedEnvironmentNodeId() const { return CachedNodeId; }

    UFUNCTION(BlueprintPure, Category="Tamer|Environment")
    FName GetCachedEnvironmentTheme() const;

    UFUNCTION(BlueprintPure, Category="Tamer|Environment")
    int32 GetDressingMeshCount() const;

    // Kept native-only so the fixed presets cannot become gameplay-authored state.
    UStaticMeshComponent* AddDecoration(const TCHAR* ComponentName, FName MeshKey, const FTransform& Transform);

private:
    enum class ETheme : uint8
    {
        None,
        Grass,
        Fire,
        Water,
        Boss
    };

    // Node variants layer location-specific dressing over the element-wide theme.
    enum class ENodeVariant : uint8
    {
        Grass,
        Start,
        Shrine,
        Camp,
        Lore,
        Fire,
        Water,
        Treasure,
        Augment,
        Boss
    };

    UFUNCTION()
    void HandleRunStateChanged(const FTamerRunState& State);

    bool IsTamerLabWorld() const;
    ETheme ResolveTheme(const FTamerRunState& State) const;
    ENodeVariant ResolveNodeVariant(const FTamerRunState& State, ETheme Theme) const;
    // The cached node is part of the dressing identity: same-element nodes still rebuild.
    void ApplyTheme(ETheme NewTheme, FName NewNodeId, ENodeVariant NewVariant);
    void BuildDressing(ETheme Theme, ENodeVariant Variant);
    void ClearDressing();

    UPROPERTY(Transient)
    TObjectPtr<UTamerRunSubsystem> RunSubsystem;

    UPROPERTY(Transient)
    TObjectPtr<AActor> DressingOwner;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UStaticMeshComponent>> DressingMeshes;

    UPROPERTY(Transient)
    TObjectPtr<UPostProcessComponent> ColorGrade;

    UPROPERTY(Transient)
    TObjectPtr<UAudioComponent> AmbientAudio;

    UPROPERTY(Transient)
    TObjectPtr<UNiagaraComponent> LeafEffect;

    // Serialized CDO references make every cook dependency explicit, while runtime loads remain optional.
    UPROPERTY()
    TMap<FName, TSoftObjectPtr<UStaticMesh>> MeshAssets;

    UPROPERTY()
    TMap<FName, TSoftObjectPtr<UTexture>> LutAssets;

    // Retained as an empty reflected compatibility slot; ambient leaves are not bound at runtime.
    UPROPERTY()
    TSoftObjectPtr<UNiagaraSystem> GrassLeafSystem;

    FName CachedNodeId = NAME_None;
    ETheme CachedTheme = ETheme::None;
};
