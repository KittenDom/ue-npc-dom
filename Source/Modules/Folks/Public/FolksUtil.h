// Copyright @subajat1 2026.

#pragma once

#include "Kismet/BlueprintFunctionLibrary.h"

#include "FolksUtil.generated.h"

/**
 * 
 */
UCLASS()
class FOLKS_API UFolksUtil : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	static bool FindRandomNavigableLocationInRadius(UWorld* world, const FVector& originLocation, const float radius, FNavLocation& navResult);
	static bool IsMoving(const APawn* pawn, const float velocityThreshold = 10.f);
};
