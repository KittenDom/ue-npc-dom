// Copyright @subajat1 2026.


#include "Characters/FolkCharacterBase.h"

#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"


AFolkCharacterBase::AFolkCharacterBase()
{
	PrimaryActorTick.bCanEverTick = false;

	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

#if WITH_EDITOR
	GetCapsuleComponent()->SetHiddenInGame(false);
#endif

	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationPitch = false;

	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = 350.f;
		GetCharacterMovement()->bOrientRotationToMovement = true;
		GetCharacterMovement()->RotationRate = FRotator(0.0f, 360.0f, 0.0f);
	}
}

void AFolkCharacterBase::GetActorEyesViewPoint(FVector& OutLocation, FRotator& OutRotation) const
{
	if (GetController() == nullptr || GetController()->IsLocalPlayerController() || eyeSightSocketName == NAME_None)
	{
		Super::GetActorEyesViewPoint(OutLocation, OutRotation);
		return;
	}

	OutLocation = GetMesh()->GetSocketLocation(eyeSightSocketName);
	OutRotation = GetMesh()->GetSocketRotation(eyeSightSocketName);
}
