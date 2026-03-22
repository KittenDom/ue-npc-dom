// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class PeepsTarget : TargetRules
{
	public PeepsTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
		ExtraModuleNames.Add("Peeps");
		RegisterModulesCreatedByRider();
	}

	private void RegisterModulesCreatedByRider()
	{
		ExtraModuleNames.AddRange(new string[]
		{
			"Folks",
			"FolksAI",
			"FolksLifeSim",
			"GenericInteractivity",
			"GenericInteractivityUI",
			"Building",
			"BuildingUI",
			"KingdomAdmin",
			"KingdomAdminUI",
			"Equipment",
			"Animal",
			"Commander",
			"Fishing",
		});
	}
}