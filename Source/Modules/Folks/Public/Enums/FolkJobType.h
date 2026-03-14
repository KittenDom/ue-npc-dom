// Copyright @subajat1 2026.

#pragma once

#include "FolkJobType.generated.h"

UENUM(BlueprintType)
enum class EFolkJobType : uint8
{
	Unemployed = 0,
	Employed = 1,
	Blacksmith = 2,
	Archer = 3,
	Soldier = 4,
	Farmer = 5,
};
