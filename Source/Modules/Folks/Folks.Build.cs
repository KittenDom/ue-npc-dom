using UnrealBuildTool;

public class Folks : ModuleRules
{
	public Folks(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
		OptimizeCode = CodeOptimization.Never;

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"AIModule",
				"CoreUObject",
				"DeveloperSettings",
				"Engine",
				"GameplayTags",
				"GameplayTasks",
				"NavigationSystem",

				"Building",
				"Equipment",
				"GenericInteractivity",
				"KingdomAdmin",
			}
		);
	}
}