using UnrealBuildTool;

public class FolksAI : ModuleRules
{
	public FolksAI(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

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
				"Engine",
				"GameplayTasks",
				"GameplayTags",
				"Json",
				"NavigationSystem",
			}
		);
	}
}