// Copyright @subajat1 2026.

#pragma once

#include "GameFramework/Actor.h"

#include "FishActor.generated.h"

/**
 * 
 */
UCLASS()
class FISHING_API AFishActor : public AActor
{
	GENERATED_BODY()

public:
	void PlayCatchMontage();

	// Your existing swim logic hooks here
	virtual void Tick(float DeltaTime) override;

private:
	void SwimUpdate(float DeltaTime); // your existing implementation

private:
	UPROPERTY()
	bool bCaught = false;

public:
	UPROPERTY(EditAnywhere)
	FName FishName;
	UPROPERTY(EditDefaultsOnly)
	UAnimMontage* CatchMontage;
	UPROPERTY(VisibleAnywhere)
	class USphereComponent* HeadVolume; // this is what overlaps the bait
	UPROPERTY(VisibleAnywhere)
	USkeletalMeshComponent* Mesh;
};
