// Copyright @subajat1 2026.


#include "FishActor.h"

void AFishActor::PlayCatchMontage()
{
	if (bCaught)
		return;
	bCaught = true;

	// Stop swimming
	SetActorTickEnabled(false);

	if (CatchMontage && Mesh->GetAnimInstance())
	{
		Mesh->GetAnimInstance()->Montage_Play(CatchMontage);
	}
}

void AFishActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AFishActor::SwimUpdate(float DeltaTime)
{
}
