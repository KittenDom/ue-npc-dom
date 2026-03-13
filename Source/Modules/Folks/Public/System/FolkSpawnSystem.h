// Copyright @subajat1 2026.

#pragma once

#include "Subsystems/WorldSubsystem.h"

#include "FolkSpawnSystem.generated.h"

/**
 * 
 */
UCLASS()
class FOLKS_API UFolkSpawnSystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void OnWorldBeginPlay(UWorld& inWorld) override;

private:
	UPROPERTY()
	bool bIsSpawned = false;
	
	UPROPERTY()
	TArray<TWeakObjectPtr<class AFolkCharacterBase>> folks;
};
