using UnrealBuildTool;

public class Building : ModuleRules
{
	public Building(ReadOnlyTargetRules Target) : base(Target)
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
				"CoreUObject",
				"DeveloperSettings",
				"Engine",

				"Equipment",
				"GenericInteractivity",
				"KingdomAdmin",
			}
		);
	}
}