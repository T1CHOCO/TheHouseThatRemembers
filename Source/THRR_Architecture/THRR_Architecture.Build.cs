using UnrealBuildTool;

public class THRR_Architecture : ModuleRules
{
	public THRR_Architecture(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"THRR_Core"
		});
	}
}
