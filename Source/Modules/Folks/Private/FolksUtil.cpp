// Copyright @subajat1 2026.


#include "FolksUtil.h"

#include "FolksSettings.h"
#include "NavigationSystem.h"
#include "GameFramework/PawnMovementComponent.h"

bool UFolksUtil::FindRandomNavigableLocationInRadius(UWorld* world, const FVector& originLocation, const float radius, FNavLocation& navResult)
{
	if (!world)
	{
		return false;
	}

	const UNavigationSystemV1* nav = UNavigationSystemV1::GetCurrent(world);
	if (!nav)
	{
		return false;
	}

	return nav->GetRandomReachablePointInRadius(originLocation, radius, navResult);
}

bool UFolksUtil::IsMoving(const APawn* pawn, const float velocityThreshold)
{
	if (!pawn)
	{
		return false;
	}
	if (!pawn->GetMovementComponent())
	{
		return false;
	}
	
	
	if (GetDefault<UFolksSettings>()->bIsDebugNavigation)
	{
		if (pawn->GetMovementComponent()->Velocity.SizeSquared() < velocityThreshold)
		{
			UE_LOG(LogTemp, Error, TEXT("Current velocity: %f"), pawn->GetMovementComponent()->Velocity.SizeSquared());	
		}
		
	}

	return pawn->GetMovementComponent()->Velocity.SizeSquared() > velocityThreshold;
}
