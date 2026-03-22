#pragma once

#include "FTC_BuildingStatusInfo.generated.h"

USTRUCT(BlueprintType)
struct FTC_BuildingStatusInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly) TWeakObjectPtr<AActor>  Building;
	UPROPERTY(BlueprintReadOnly) FString                 BuildingName;
	UPROPERTY(BlueprintReadOnly) int32                   MaxOccupants      = 0;
	UPROPERTY(BlueprintReadOnly) int32                   CurrentOccupants  = 0;
	UPROPERTY(BlueprintReadOnly) int32                   PendingTickets    = 0;
	// UPROPERTY(BlueprintReadOnly) EBuildingCommandState   CommandState      = EBuildingCommandState::Active;
	UPROPERTY(BlueprintReadOnly) bool                    bHasNoWorker      = false;
	UPROPERTY(BlueprintReadOnly) bool                    bIsFullyOccupied  = false;
};