// Copyright @subajat1 2026.


#include "Characters/FolkCharacterBase.h"

#include "TC_BuildingBase.h"
#include "TC_BuildingUtil.h"
#include "TC_KingdomAdminSystem.h"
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
		const FString ownerNameStr = FString::Printf(TEXT("[%s] %s"), *UEnum::GetDisplayValueAsText(jobType).ToString(), *GetName());
		interactiveComponent->SetOwnerNameText(FText::FromString(ownerNameStr));

		switch (jobType)
		{
			case EFolkJobType::Unemployed:
				interactiveComponent->SetInteractionNameText(FText::FromString("Employ"));
				break;
			case EFolkJobType::TransitioningToIdle:
				interactiveComponent->SetInteractionNameText(FText::FromString("?"));
				break;
			case EFolkJobType::TransitioningToUnemployed:
				interactiveComponent->SetInteractionNameText(FText::FromString("?"));
				break;

			case EFolkJobType::Idle:
				interactiveComponent->SetInteractionNameText(FText::FromString("Unemploy"));
				break;
			case EFolkJobType::TransitioningToJob:
				break;

			case EFolkJobType::Blacksmith:
				interactiveComponent->SetInteractionNameText(FText::FromString(""));
				break;
			case EFolkJobType::Crafter:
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

	if (jobType == EFolkJobType::Unemployed)
	{
		ATC_BuildingBase* targetBuilding = UTC_BuildingUtil::GetBuildingByTag(GetWorld(), "building.bonfire");
		if (!targetBuilding)
		{
			return;
		}
		jobType = EFolkJobType::TransitioningToIdle;
		mover->MoveToActor(targetBuilding);

		UpdateInteractiveComponent();
	}

	if (jobType == EFolkJobType::Idle)
	{
		// TODO: proceed in job component -> jobType = EFolkJobType::TransitioningToUnemployed;
		jobType = EFolkJobType::Unemployed;
		mover->MoveToNewRandomLocation();

		if (!GetWorld())
		{
			return;
		}
		UTC_KingdomAdminSystem* kingdomAdmin = GetWorld()->GetSubsystem<UTC_KingdomAdminSystem>();
		if (!kingdomAdmin)
		{
			return;
		}
		kingdomAdmin->DeregisterPeople(this);

		UpdateInteractiveComponent();
	}
}

void AFolkCharacterBase::UpdateEnterBuildingArea(const TArray<FName> buildingTags)
{
	if (jobType == EFolkJobType::TransitioningToIdle)
	{
		if (buildingTags.Contains("building.bonfire"))
		{
			jobType = EFolkJobType::Idle;

			UpdateInteractiveComponent();

			if (!GetWorld())
			{
				return;
			}
			UTC_KingdomAdminSystem* kingdomAdmin = GetWorld()->GetSubsystem<UTC_KingdomAdminSystem>();
			if (!kingdomAdmin)
			{
				return;
			}
			kingdomAdmin->RegisterPeople(this);
		}
	}

	if (jobType == EFolkJobType::TransitioningToJob)
	{
		if (buildingTags.Contains("building.workshop"))
		{
			jobType = EFolkJobType::Crafter;
		}

		if (buildingTags.Contains("building.blacksmith"))
		{
			jobType = EFolkJobType::Blacksmith;
		}

		UpdateInteractiveComponent();
	}
}

void AFolkCharacterBase::UpdateLeaveBuildingArea(const TArray<FName> buildingTags)
{
}

void AFolkCharacterBase::RequestComeToBuilding(AActor* buildingActor)
{
	if (!buildingActor)
	{
		return;
	}

	if (!GetController())
	{
		return;
	}

	const UFolkMover* mover = GetController()->FindComponentByClass<UFolkMover>();
	if (!mover)
	{
		return;
	}

	const TArray<FName> buildingTags = {
		"building.blacksmith",
		"building.workshop",
		"building.tower"
	};

	const bool bValidOccupiableBuilding = buildingActor->Tags.ContainsByPredicate([buildingTags](const FName tag)
	{
		return buildingTags.Contains(tag);
	});

	if (bValidOccupiableBuilding)
	{
		jobType = EFolkJobType::TransitioningToJob;
	}

	mover->MoveToLocation(buildingActor->GetActorLocation() + FVector(75, 75, 0), 125.f);
}

void AFolkCharacterBase::RequestLeaveToBuilding(AActor* buildingActor)
{
}
