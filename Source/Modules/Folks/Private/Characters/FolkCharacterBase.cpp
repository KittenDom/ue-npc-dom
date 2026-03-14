// Copyright @subajat1 2026.


#include "Characters/FolkCharacterBase.h"

#include "Components/CapsuleComponent.h"
#include "Components/FolkMover.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Modules/GenericInteractivity/Public/GI_InteractiveComponent.h"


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

	interactiveComponent = CreateDefaultSubobject<UGI_InteractiveComponent>("InteractiveComponent");
	interactiveComponent->SetupAttachment(RootComponent);
	UpdateInteractiveComponent();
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

void AFolkCharacterBase::UpdateInteractiveComponent() const
{
	// todo: to be set from DT
	if (interactiveComponent)
	{
		interactiveComponent->SetOwnerNameText(UEnum::GetDisplayValueAsText(jobType));

		switch (jobType)
		{
			case EFolkJobType::Unemployed:
				interactiveComponent->SetInteractionNameText(FText::FromString("Employ"));
				break;
			case EFolkJobType::Employed:
				interactiveComponent->SetInteractionNameText(FText::FromString(""));
				break;
			case EFolkJobType::Blacksmith:
				interactiveComponent->SetInteractionNameText(FText::FromString(""));
				break;
			case EFolkJobType::Archer:
				interactiveComponent->SetInteractionNameText(FText::FromString(""));
				break;
			case EFolkJobType::Soldier:
				interactiveComponent->SetInteractionNameText(FText::FromString(""));
				break;
			case EFolkJobType::Farmer:
				interactiveComponent->SetInteractionNameText(FText::FromString(""));
				break;
		}
	}
}

void AFolkCharacterBase::ProceedInteractiveRequest()
{
	if (!GetController())
	{
		return;
	}
	UFolkMover* mover = GetController()->FindComponentByClass<UFolkMover>();

	if (!mover)
	{
		return;
	}

	switch (jobType)
	{
		case EFolkJobType::Unemployed:
			mover->MoveToNewRandomLocation(); // placeholder
			break;
		case EFolkJobType::Employed:
			break;
		case EFolkJobType::Blacksmith:
			break;
		case EFolkJobType::Archer:
			break;
		case EFolkJobType::Soldier:
			break;
		case EFolkJobType::Farmer:
			break;
	}
}
