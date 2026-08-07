using UnrealBuildTool;

public class UnrealEditorTarget : TargetRules
{
    public UnrealEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V7;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.AddRange(new[] { "TamerRuntime", "TamerEditor" });
    }
}
