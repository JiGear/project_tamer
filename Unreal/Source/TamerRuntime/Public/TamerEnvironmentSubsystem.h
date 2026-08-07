#pragma once

#include "Subsystems/WorldSubsystem.h"
#include "TamerRunTypes.h"
#include "TamerEnvironmentSubsystem.generated.h"

class AActor;
class UPostProcessComponent;
class UStaticMeshComponent;
class UTamerRunSubsystem;

/** Native-only, runtime dressing for the Episode 1 lab. It never changes the map package. */
UCLASS()
class TAMERRUNTIME_API UTamerEnvironmentSubsystem final : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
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
    UStaticMeshComponent* AddDecoration(const TCHAR* ComponentName, const TCHAR* MeshPath, const FTransform& Transform);

private:
    enum class ETheme : uint8
    {
        None,
        Grass,
        Fire,
        Water,
        Boss
    };

    UFUNCTION()
    void HandleRunStateChanged(const FTamerRunState& State);

    bool IsTamerLabWorld() const;
    ETheme ResolveTheme(const FTamerRunState& State) const;
    void ApplyTheme(ETheme NewTheme);
    void BuildDressing(ETheme Theme);
    void ClearDressing();

    UPROPERTY(Transient)
    TObjectPtr<UTamerRunSubsystem> RunSubsystem;

    UPROPERTY(Transient)
    TObjectPtr<AActor> DressingOwner;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UStaticMeshComponent>> DressingMeshes;

    UPROPERTY(Transient)
    TObjectPtr<UPostProcessComponent> ColorGrade;

    FName CachedNodeId = NAME_None;
    ETheme CachedTheme = ETheme::None;
};
