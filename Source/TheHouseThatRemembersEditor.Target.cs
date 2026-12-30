using UnrealBuildTool;
using System.Collections.Generic;

public class TheHouseThatRemembersEditorTarget : TargetRules
{
	public TheHouseThatRemembersEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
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
