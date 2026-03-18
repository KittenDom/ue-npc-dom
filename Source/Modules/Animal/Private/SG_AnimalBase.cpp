// Copyright @subajat1 2026.


#include "SG_AnimalBase.h"

ASG_AnimalBase::ASG_AnimalBase()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ASG_AnimalBase::BeginPlay()
{
	Super::BeginPlay();

	Tags.Emplace(FName("huntable"));
}
