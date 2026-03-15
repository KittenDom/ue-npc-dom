// Copyright @subajat1 2026.

#pragma once

#include "TC_EquipItem.h"
#include "Engine/DeveloperSettings.h"
#include "Enums/TC_BuildingType.h"

#include "TC_BuildingSettings.generated.h"

/**
 * 
 */
UCLASS(config=BuildingSettings, defaultconfig, meta=(DisplayName="Peeps - Building Settings"))
class UTC_BuildingSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UTC_BuildingSettings();

public:
	UPROPERTY(Config, EditAnywhere, Category="Building - Equip. Item")
	TMap<EBuildingType, TSubclassOf<ATC_EquipItem>> BuildingProductMap;

	UPROPERTY(Config, EditAnywhere, Category="Building - Tag Register")
	TArray<FName> DefenseBuildingTags;

	UPROPERTY(Config, EditAnywhere, Category="Building - Tag Register")
	TArray<FName> ProductionBuildingTags;
};
