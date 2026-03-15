// Copyright @subajat1 2026.

#pragma once

#include "TC_BuildingType.generated.h"

UENUM(BlueprintType)
enum class EBuildingType : uint8
{
	Unknown = 0,
	Bonfire = 1,
	Castle = 2,
	Blacksmith = 3,
	Workshop = 4,
	Tower = 5,
	Farm = 6,
};
