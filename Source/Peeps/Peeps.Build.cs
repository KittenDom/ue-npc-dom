// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Peeps : ModuleRules
{
	public Peeps(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		OptimizeCode = CodeOptimization.Never;

		PublicDependencyModuleNames.AddRange(new string[]
		{
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"GameplayAbilities",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",

			"GenericInteractivity",
			"Fishing",
		});

		PublicIncludePaths.AddRange(new string[]
		{
			"Peeps",
			"Peeps/Variant_Platforming",
			"Peeps/Variant_Platforming/Animation",
			"Peeps/Variant_Combat",
			"Peeps/Variant_Combat/AI",
			"Peeps/Variant_Combat/Animation",
			"Peeps/Variant_Combat/Gameplay",
			"Peeps/Variant_Combat/Interfaces",
			"Peeps/Variant_Combat/UI",
			"Peeps/Variant_SideScrolling",
			"Peeps/Variant_SideScrolling/AI",
			"Peeps/Variant_SideScrolling/Gameplay",
			"Peeps/Variant_SideScrolling/Interfaces",
			"Peeps/Variant_SideScrolling/UI"
		});
	}
}