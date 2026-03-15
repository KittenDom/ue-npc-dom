// Copyright @subajat1 2026.


#include "TC_BuildingAdmin.h"

void UTC_BuildingAdmin::UpdateBuildingUIVisibility(const ATC_BuildingBase* building, const bool bIsVisible) const
{
	BuildingUIVisibilityChanged.Broadcast(building, bIsVisible);
}
