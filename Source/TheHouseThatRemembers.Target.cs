using UnrealBuildTool;
using System.Collections.Generic;

public class TheHouseThatRemembersTarget : TargetRules
{
	public TheHouseThatRemembersTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
		ExtraModuleNames.AddRange(new string[]
		{
			"THRR_Core",
			"THRR_Architecture",
			"THRR_Interaction"
		});
	}
}
