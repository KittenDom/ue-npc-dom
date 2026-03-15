// Copyright @subajat1 2026.

#pragma once

#include "Engine/DeveloperSettings.h"

#include "FolksSettings.generated.h"

/**
 * 
 */
UCLASS(config=PeepsFolksSettings, defaultconfig, meta=(DisplayName="Peeps - Folks Settings"))
class UFolksSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UFolksSettings();

public:
	UPROPERTY(Config, EditAnywhere, Category = "Folks - AI Asset")
	TSoftObjectPtr<class UBehaviorTree> DefaultBehaviorTree = nullptr;

	UPROPERTY(Config, EditAnywhere, Category = "Folks - AI Setup Delays")
	float OnPossessedPawnDelayTime = 1.f;

	UPROPERTY(Config, EditAnywhere, Category = "Folks - AI Check")
	float OnCheckTime = 1.f;
	
	UPROPERTY(Config, EditAnywhere, Category = "Folks - AI Check")
	TSubclassOf<class AFolkCharacterBase> FolkCharacterClass = nullptr;

	UPROPERTY(Config, EditAnywhere, Category = "Folks - Spawn System")
	int32 InitialSpawnCount = 50;

	UPROPERTY(Config, EditAnywhere, Category = "Folks - AI Navigation")
	bool bIsDebugNavigation = false;
	
	UPROPERTY(Config, EditAnywhere, Category = "Folks - AI Navigation")
	bool bIsRoutineCheckEnabled = false;

	UPROPERTY(Config, EditAnywhere, Category = "Folks - Mover Component")
	float FindLocationRadius = 500.f;

	UPROPERTY(Config, EditAnywhere, Category = "Folks - Mover Component")
	float AcceptableRadius = 50.f;

	UPROPERTY(Config, EditAnywhere, Category = "Folks - Mover Component")
	float MoverComponentPulseInterval = .5f;

	UPROPERTY(Config, EditAnywhere, Category = "Folks - Mover Component")
	float SluggishSpeedThreshold = 100.f;

	UPROPERTY(Config, EditAnywhere, Category = "Folks - Debugging")
	TArray<FString> FolkNames;
};
