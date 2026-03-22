// Copyright @subajat1 2026.

#pragma once

#include "TC_BuildingBase.h"
#include "Subsystems/WorldSubsystem.h"

#include "TC_BuildingAdmin.generated.h"

/**
 * 
 */
UCLASS()
class BUILDING_API UTC_BuildingAdmin : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	// void RegisterBuilding(UBuildingCommandComponent* Building);
	// void UnregisterBuilding(UBuildingCommandComponent* Building);

public:
	DECLARE_MULTICAST_DELEGATE_TwoParams(FTC_BuildingUIVisibilityChanged, const ATC_BuildingBase* building, const bool bVisible);
	FTC_BuildingUIVisibilityChanged BuildingUIVisibilityChanged;

public:
	void UpdateBuildingUIVisibility(const ATC_BuildingBase* building, const bool bIsVisible) const;

private:
	UPROPERTY(EditDefaultsOnly)
	bool bUIVisible = false;
};
