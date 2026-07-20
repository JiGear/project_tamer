// Copyright (c) project_tamer. 학습용 프로토타입.

using UnrealBuildTool;

public class Tamer : ModuleRules
{
	public Tamer(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		// 게임에 필요한 기본 모듈 + AI 모듈(AIController, 내비게이션 등)
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"AIModule",
			"NavigationSystem"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
