// Copyright @subajat1 2026.

#pragma once

#include "Subsystems/WorldSubsystem.h"

#include "TC_KingdomAdminSystem.generated.h"

/**
 * 
 */
UCLASS()
class KINGDOMADMIN_API UTC_KingdomAdminSystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	void RegisterPeople(APawn* people);
	void DeregisterPeople(APawn* people);
	
	APawn* GetRandomIdlePeople();

private:
	UPROPERTY()
	TArray<TWeakObjectPtr<APawn>> peopleList;
};
