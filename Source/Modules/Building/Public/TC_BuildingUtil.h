// Copyright @subajat1 2026.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "TC_BuildingUtil.generated.h"

/**
 * 
 */
UCLASS()
class BUILDING_API UTC_BuildingUtil : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	
	static class ATC_BuildingBase* GetBuildingByTag(const UWorld* worldContext, const FName tag);
};
