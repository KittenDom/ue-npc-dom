// Copyright @subajat1 2026.


#include "System/FolkSpawnSystem.h"

#include "FolksSettings.h"
#include "FolksUtil.h"
#include "Characters/FolkCharacterBase.h"
#include "Kismet/KismetMathLibrary.h"

void UFolkSpawnSystem::OnWorldBeginPlay(UWorld& inWorld)
{
	Super::OnWorldBeginPlay(inWorld);

	if (!inWorld.IsValidLowLevel())
	{
		return;
	}

	for (int i = 0; i < GetDefault<UFolksSettings>()->InitialSpawnCount; ++i)
	{
		FNavLocation navLocation;
		const bool bResult = UFolksUtil::FindRandomNavigableLocationInRadius(&inWorld, FVector::ZeroVector, 2000.f, navLocation);
		
		if (!bResult || navLocation.Location == FVector::ZeroVector)
		{
			continue;
		}
		
		FRotator randomRotationNoRoll;
		randomRotationNoRoll.Yaw = FMath::FRand() * 360.f;
		randomRotationNoRoll.Roll = 0.f;
		randomRotationNoRoll.Pitch = 0.f;
		
		FActorSpawnParameters spawnParam;
		spawnParam.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		if (AFolkCharacterBase* spawnedFolk = inWorld.SpawnActor<AFolkCharacterBase>(GetDefault<UFolksSettings>()->FolkCharacterClass, navLocation.Location, randomRotationNoRoll, spawnParam))
		{
			folks.Emplace(spawnedFolk);
		}
	}
}
