// Copyright @subajat1 2026.

#pragma once

#include "Engine/DeveloperSettings.h"

#include "GI_InteractivitySettings.generated.h"

/**
 * 
 */
UCLASS(config=InteractivitySettings, defaultconfig, meta=(DisplayName="Interactivity Settings"))
class UGI_InteractivitySettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UGI_InteractivitySettings();

public:
	UPROPERTY(Config, EditDefaultsOnly, Category="Interaction")
	TSoftObjectPtr<UMaterialInterface> highlightMaterial = nullptr;

	UPROPERTY(Config, EditDefaultsOnly, Category="Interaction")
	TSoftObjectPtr<UMaterialInterface> vicinityMaterial;
};
