// Copyright (c) project_tamer. 학습용 프로토타입.

using UnrealBuildTool;
using System.Collections.Generic;

public class TamerTarget : TargetRules
{
	public TamerTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Tamer");
	}
}
