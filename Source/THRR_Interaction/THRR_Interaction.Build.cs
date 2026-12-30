using UnrealBuildTool;

public class THRR_Interaction : ModuleRules
{
	public THRR_Interaction(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"EnhancedInput",
			"THRR_Core"
		});
	}
}
