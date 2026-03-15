// Copyright @subajat1 2026.

#pragma once

#include "UObject/Interface.h"

#include "TC_KingdomPeopleInterface.generated.h"

UINTERFACE()
class UTC_KingdomPeopleInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class KINGDOMADMIN_API ITC_KingdomPeopleInterface
{
	GENERATED_BODY()

public:
	virtual bool IsIdle() const = 0;
};
