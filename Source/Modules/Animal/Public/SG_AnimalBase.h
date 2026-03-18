// Copyright @subajat1 2026.

#pragma once

#include "GameFramework/Pawn.h"

#include "SG_AnimalBase.generated.h"

UCLASS()
class ANIMAL_API ASG_AnimalBase : public APawn
{
	GENERATED_BODY()

public:
	ASG_AnimalBase();

protected:
	virtual void BeginPlay() override;
};
