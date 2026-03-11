// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PeepsGameMode.generated.h"

/**
 *  Simple GameMode for a third person game
 */
UCLASS(abstract)
class APeepsGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	
	/** Constructor */
	APeepsGameMode();
};



