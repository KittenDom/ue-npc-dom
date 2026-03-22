// Copyright @subajat1 2026.

#pragma once

#include "TC_TicketPriority.generated.h"

UENUM(BlueprintType)
enum class ETC_TicketPriority : uint8
{
	Important,          // MaxRetries = 5
	SlightlyImportant   // MaxRetries = 2
};
