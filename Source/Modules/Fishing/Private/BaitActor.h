// Copyright @subajat1 2026.

#pragma once

#include "GameFramework/Actor.h"

#include "BaitActor.generated.h"

/**
 * 
 */
UCLASS()
class FISHING_API ABaitActor : public AActor
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	                    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	                    bool bFromSweep, const FHitResult& SweepResult);

public:
	UPROPERTY()
	class UAbilitySystemComponent* OwningASC; // set by GA_Fishing on spawn

	UPROPERTY(VisibleAnywhere)
	class USphereComponent* OverlapSphere;
};
