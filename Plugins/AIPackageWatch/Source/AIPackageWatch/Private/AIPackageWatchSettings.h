// Copyright @subajat1 2026.

#pragma once

#include "Engine/DeveloperSettings.h"

#include "AIPackageWatchSettings.generated.h"

/**
 * 
 */
UCLASS(config=AIPackageWatchSettings, defaultconfig, meta=(DisplayName="Bean AI Package Watch Settings"))
class UAIPackageWatchSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UAIPackageWatchSettings();

public:
	UPROPERTY(EditAnywhere, Category="AI Package Watch - Request/Response")
	FString Host = TEXT("http://127.0.0.1");

	UPROPERTY(EditAnywhere, Category="AI Package Watch - Request/Response")
	int32 Port = 30010;

	// Fill in your UGameInstanceSubsystem class that handle AI Debug System
	UPROPERTY(EditAnywhere, Category="AI Package Watch - RemoteObjectCall")
	FString AIDebugSystemObjectPath = TEXT("/Script/FolksAI.Default__FolksAIDebugSystem");
	
	UPROPERTY(EditAnywhere, Category="AI Package Watch - RemoteObjectCall")
	float UpdateIntervalSecs = .2f;
};
