// Copyright @subajat1 2026.


#include "Components/FolkMover.h"

#include "AIController.h"
#include "FolksSettings.h"
#include "FolksUtil.h"
#include "Navigation/PathFollowingComponent.h"


UFolkMover::UFolkMover()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UFolkMover::BeginPlay()
{
	Super::BeginPlay();

	if (const AAIController* aic = Cast<AAIController>(GetOwner()))
	{
		if (!aic->GetPathFollowingComponent()->OnRequestFinished.IsBoundToObject(this))
		{
			aic->GetPathFollowingComponent()->OnRequestFinished.AddUObject(this, &ThisClass::OnPathFollowingRequestFinished);
		}
	}

	if (!GetWorld())
	{
		return;
	}

	GetWorld()->GetTimerManager().SetTimer(
		moverPulseTimerHandle,
		FTimerDelegate::CreateUObject(this, &UFolkMover::OnMoverComponentPulse),
		GetDefault<UFolksSettings>()->MoverComponentPulseInterval,
		true);

}

void UFolkMover::EndPlay(const EEndPlayReason::Type reason)
{
	if (const AAIController* aic = Cast<AAIController>(GetOwner()))
	{
		aic->GetPathFollowingComponent()->OnRequestFinished.RemoveAll(this);
	}

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(moverPulseTimerHandle);
	}

	Super::EndPlay(reason);
}

void UFolkMover::MoveToNewRandomLocation()
{
	if (bIsMoving)
	{
		return;
	}

	if (!GetWorld())
	{
		return;
	}

	if (!GetOwner())
	{
		return;
	}

	AAIController* aic = Cast<AAIController>(GetOwner());
	if (!aic)
	{
		return;
	}
	if (!aic->GetPawn())
	{
		return;
	}

	FNavLocation navResult;
	const bool bSuccess = UFolksUtil::FindRandomNavigableLocationInRadius(GetWorld(), aic->GetPawn()->GetActorLocation(), GetDefault<UFolksSettings>()->FindLocationRadius, navResult);
	if (!bSuccess)
	{
		return;
	}

	FAIMoveRequest request;
	request.SetGoalLocation(navResult.Location);
	request.SetAcceptanceRadius(GetDefault<UFolksSettings>()->AcceptableRadius);

	const FPathFollowingRequestResult result = aic->MoveTo(request);

#if WITH_EDITOR
	if (GetDefault<UFolksSettings>()->bIsDebugNavigation)
	{
		DrawDebugLine(GetWorld(), navResult.Location, navResult.Location + FVector(0, 0, 400.f), FColor::Orange, false, 5.f, 0, 5.f);
	}
#endif

	if (result.MoveId != FAIRequestID::InvalidRequest)
	{
		bIsMoving = true;
		moveID = result.MoveId;
		moveLocation = navResult.Location;

		UE_LOG(LogTemp, Warning, TEXT("%hs | %s is moving!"), __FUNCTION__, *GetOwner()->GetName());
	}
}

void UFolkMover::MoveToActor(AActor* targetActor) const
{
	if (!targetActor)
	{
		return;
	}

	AAIController* aic = Cast<AAIController>(GetOwner());
	if (!aic)
	{
		return;
	}
	if (!aic->GetPawn())
	{
		return;
	}

	aic->MoveToActor(targetActor, 100.f);
}

void UFolkMover::MoveToLocation(const FVector& targetLocation, const float acceptanceRadius) const
{
	if (targetLocation == FVector::ZeroVector)
	{
		return;
	}

	AAIController* aic = Cast<AAIController>(GetOwner());
	if (!aic)
	{
		return;
	}
	if (!aic->GetPawn())
	{
		return;
	}

	DrawDebugLine(GetWorld(), targetLocation, targetLocation + FVector(0, 0, 200), FColor::Green, false, 5.f, 0, 5);

	EPathFollowingRequestResult::Type result = aic->MoveToLocation(targetLocation, acceptanceRadius);
	
	UE_LOG(LogTemp, Warning, TEXT("%hs: %s"), __FUNCTION__, *UEnum::GetDisplayValueAsText(result).ToString());
}

void UFolkMover::MoveToIdleLocation(const float radius)
{
	if (!GetWorld())
	{
		return;
	}

	if (!GetOwner())
	{
		return;
	}

	AAIController* aic = Cast<AAIController>(GetOwner());
	if (!aic)
	{
		return;
	}
	if (!aic->GetPawn())
	{
		return;
	}

	FNavLocation navResult;
	const bool bSuccess = UFolksUtil::FindRandomNavigableLocationInRadius(GetWorld(), aic->GetPawn()->GetActorLocation(), radius, navResult);
	if (!bSuccess)
	{
		return;
	}

	FAIMoveRequest request;
	request.SetGoalLocation(navResult.Location);
	request.SetAcceptanceRadius(GetDefault<UFolksSettings>()->AcceptableRadius);

	const FPathFollowingRequestResult result = aic->MoveTo(request);

#if WITH_EDITOR
	if (GetDefault<UFolksSettings>()->bIsDebugNavigation)
	{
		DrawDebugLine(GetWorld(), navResult.Location, navResult.Location + FVector(0, 0, 200.f), FColor::Magenta, false, 5.f, 0, 5.f);
	}
#endif

	if (result.MoveId != FAIRequestID::InvalidRequest)
	{
		bIsMoving = true;
		moveID = result.MoveId;
		moveLocation = navResult.Location;

		UE_LOG(LogTemp, Warning, TEXT("%hs | %s is moving to idle location!"), __FUNCTION__, *GetOwner()->GetName());
	}
}

void UFolkMover::OnPathFollowingRequestFinished(FAIRequestID requestID, const FPathFollowingResult& result)
{
	UE_LOG(LogTemp, Warning, TEXT("requestID: %d; FPathFollowingResult: %s | %hs"), requestID.GetID(), *result.ToString(), __FUNCTION__);

	if (requestID.IsEquivalent(moveID))
	{
		bIsMoving = false;
	}
}

void UFolkMover::OnMoverComponentPulse()
{
	const AAIController* aic = Cast<AAIController>(GetOwner());
	if (!aic)
	{
		return;
	}
	if (!aic->GetPawn())
	{
		return;
	}

	const bool bSpeedFellBellowThreshold = UFolksUtil::IsMoving(aic->GetPawn(), GetDefault<UFolksSettings>()->SluggishSpeedThreshold);

	if (GetDefault<UFolksSettings>()->bIsDebugNavigation)
	{
		UE_LOG(LogTemp, Warning, TEXT("bSpeedFellBellowThreshold: [%s] %s | moveID: %d | %hs"), bSpeedFellBellowThreshold ? TEXT("TRUE") : TEXT("FALSE"), *aic->GetPawn()->GetName(), moveID.GetID(), __FUNCTION__);
	}

	if (!bSpeedFellBellowThreshold)
	{
		if (!GetWorld())
		{
			return;
		}

		FCollisionQueryParams collisionParams;
		collisionParams.AddIgnoredActor(aic->GetPawn());

		FHitResult hit;
		const bool bHitResult = GetWorld()->LineTraceSingleByChannel(
			hit,
			aic->GetPawn()->GetActorLocation(),
			moveLocation,
			ECC_Visibility,
			collisionParams);

#if WITH_EDITOR
		if (GetDefault<UFolksSettings>()->bIsDebugNavigation)
		{
			UE_LOG(LogTemp, Warning, TEXT("Trace when bSpeedFellBellowThreshold: bHitResult: %s"), bHitResult ? TEXT("TRUE") : TEXT("FALSE"));
			DrawDebugLine(GetWorld(), aic->GetPawn()->GetActorLocation(), moveLocation, FColor::Red, false, 5.f, 0, 3.f);
		}
#endif

		if (bHitResult)
		{
			bIsMoving = false;
		}
	}
}
