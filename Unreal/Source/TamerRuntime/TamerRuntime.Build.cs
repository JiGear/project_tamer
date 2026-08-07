using UnrealBuildTool;

public class TamerRuntime : ModuleRules
{
    public TamerRuntime(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "GameplayTags",
            "Niagara",
            "Slate",
            "SlateCore",
            "UMG"
        });
    }
}
