// Copyright @subajat1 2026.

#pragma once

#include "AITypes.h"
#include "Components/ActorComponent.h"
#include "Navigation/PathFollowingComponent.h"

#include "FolkMover.generated.h"


UCLASS(ClassGroup=(Folks), meta=(BlueprintSpawnableComponent))
class FOLKS_API UFolkMover : public UActorComponent
{
	GENERATED_BODY()

public:
	UFolkMover();
	
protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type reason) override;

public:
	void MoveToNewRandomLocation();
	void MoveToActor(AActor* targetActor) const;
	void MoveToLocation(const FVector& targetLocation, const float acceptanceRadius) const;
	void MoveToIdleLocation(const float radius);

	bool IsMoving() const { return bIsMoving; }
	

private:
	void OnPathFollowingRequestFinished(FAIRequestID requestID, const FPathFollowingResult& result);
	
	// handlers
private:
	void OnMoverComponentPulse();
	
private:
	UPROPERTY(Transient)
	bool bIsMoving = false;

	UPROPERTY(Transient)
	FAIRequestID moveID;
	
	UPROPERTY(Transient)
	FVector moveLocation = FVector::ZeroVector;
	
private:
	FTimerHandle moverPulseTimerHandle;
};
