using UnrealBuildTool;

public class TamerEditor : ModuleRules
{
    public TamerEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PrivateDependencyModuleNames.AddRange(new[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "UnrealEd",
            "Kismet",
            "BlueprintGraph",
            "SlateCore",
            "AssetRegistry",
            "AssetTools",
            "GameplayTags",
            "TamerRuntime"
        });
    }
}
