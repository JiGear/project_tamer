// Copyright (c) project_tamer. 학습용 프로토타입.

using UnrealBuildTool;
using System.Collections.Generic;

public class TamerEditorTarget : TargetRules
{
	public TamerEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Tamer");
	}
}
