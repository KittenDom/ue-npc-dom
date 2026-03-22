// Copyright @subajat1 2026.

#pragma once

#include "TC_TicketState.generated.h"

UENUM(BlueprintType)
enum class ETC_TicketState : uint8
{
	Pending,     // Issued, awaiting NPC assignment
	Assigned,    // NPC accepted, moving to building
	Fulfilled,   // NPC arrived and validated on arrival
	Cancelled,   // Issuer (building) destroyed — no retry
	Failed       // Retries exhausted — notify building
};