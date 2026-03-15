// Copyright @subajat1 2026.

#pragma once

#include "TC_BuildingState.generated.h"

UENUM(BlueprintType)
enum class ETC_BuildingState : uint8
{
	Unknown = 0,
	NotReady = 1,
	InProgress = 2,
	Ready = 3,
};
