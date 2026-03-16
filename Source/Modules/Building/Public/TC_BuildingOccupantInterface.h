// Copyright @subajat1 2026.

#pragma once

#include "UObject/Interface.h"

#include "TC_BuildingOccupantInterface.generated.h"

UINTERFACE()
class UTC_BuildingOccupantInterface : public UInterface
{
	GENERATED_BODY()
};

class BUILDING_API ITC_BuildingOccupantInterface
{
	GENERATED_BODY()

public:
	virtual void UpdateEnterBuildingArea(const TArray<FName> buildingTags, const bool bAsOccupant) = 0;
	virtual void UpdateLeaveBuildingArea(const TArray<FName> buildingTags) = 0;
	virtual void RequestComeToBuilding(AActor* buildingActor, const bool bAsOccupant) = 0;
	virtual void RequestLeaveToBuilding(AActor* buildingActor) = 0;
	virtual void MoveToIdleLocation() = 0;
	virtual void GrantEquipItem(class ATC_EquipItem* itemToEquipActor) = 0;

	virtual AActor* GetOccupiedBuildingRefActor() = 0;
	
};
