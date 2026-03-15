// Copyright @subajat1 2026.

#pragma once

#include "FolkJobType.generated.h"

UENUM(BlueprintType)
enum class EFolkJobType : uint8
{
	Unemployed = 0,
	TransitioningToIdle = 1,
	TransitioningToUnemployed = 2,
	Idle = 3,
	TransitioningToJob = 4,
	Blacksmith = 5,
	Crafter = 6,
	Archer = 7,
	Soldier = 8,
	Farmer = 9,
	Builder = 10,
};
