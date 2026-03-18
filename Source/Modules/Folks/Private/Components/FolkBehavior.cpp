// Copyright @subajat1 2026.


#include "Components/FolkBehavior.h"

#include "Components/FolkMover.h"

UFolkBehavior::UFolkBehavior()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UFolkBehavior::Hunting(AActor* hunt) const
{
	if (!hunt)
	{
		return;
	}

	UFolkMover* mover = GetOwner()->GetComponentByClass<UFolkMover>();
	mover->MoveToLocation(hunt->GetActorLocation(), 700.f);
}
