// Copyright @subajat1 2026.


#include "TC_BuildingUtil.h"

#include "EngineUtils.h"
#include "TC_BuildingBase.h"

ATC_BuildingBase* UTC_BuildingUtil::GetBuildingByTag(const UWorld* worldContext, const FName tag)
{
	if (!worldContext)
	{
		return nullptr;
	}

	for (TActorIterator<ATC_BuildingBase> Itr(worldContext); Itr; ++Itr)
	{
		ATC_BuildingBase* building = *Itr;
		if (building && building->ActorHasTag(tag))
		{
			return building;
		}
	}

	return nullptr;
}
