// Copyright @subajat1 2026.

#pragma once

#include "Components/ActorComponent.h"

#include "FolkBehavior.generated.h"


UCLASS(ClassGroup=(Folks), meta=(BlueprintSpawnableComponent))
class FOLKS_API UFolkBehavior : public UActorComponent
{
	GENERATED_BODY()

public:
	UFolkBehavior();
	
public:
	void Hunting(AActor* hunt) const;
};
