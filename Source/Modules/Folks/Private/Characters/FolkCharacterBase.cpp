// Copyright @subajat1 2026.


#include "Characters/FolkCharacterBase.h"

#include "FolksSettings.h"
#include "FolksUtil.h"
#include "TC_BuildingBase.h"
#include "TC_BuildingUtil.h"
#include "TC_EquipItem.h"
#include "TC_KingdomAdminSystem.h"
#include "Components/CapsuleComponent.h"
#include "Components/FolkMover.h"
#include "Controllers/FolkController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Modules/GenericInteractivity/Public/GI_InteractiveComponent.h"
#include "Perception/AISenseConfig_Sight.h"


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
	UpdateJob(EFolkJobType::Unemployed);

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(
			jobPulseTimerHandle,
			FTimerDelegate::CreateUObject(this, &AFolkCharacterBase::OnJobPulse),
			1.f,
			true);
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


void AFolkCharacterBase::UpdateJob(const EFolkJobType newJobType)
{
	UpdateInteractiveComponent();

	jobHistory += UEnum::GetDisplayValueAsText(jobType).ToString() + TEXT(" <- ");

	if (jobType == newJobType)
	{
		return;
	}
	jobType = newJobType;

}

void AFolkCharacterBase::OnJobPulse()
{
	if (jobType == EFolkJobType::TransitioningToUnemployed)
	{
		UFolksUtil::IsMoving(this, 100.f);
		UpdateJob(EFolkJobType::Unemployed);
	}
}

void AFolkCharacterBase::OnMoveToIdleLocation()
{
	if (GetController())
	{
		if (UFolkMover* mover = GetController()->FindComponentByClass<UFolkMover>())
		{
			mover->MoveToIdleLocation(1000.f);
		}
	}
	moveToIdleLocationTimerHandle.Invalidate();
}

void AFolkCharacterBase::UpdateInteractiveComponent() const
{
	// todo: to be set from DT
	if (interactiveComponent)
	{
		const FString ownerNameStr = FString::Printf(TEXT("[%s] %s"), *UEnum::GetDisplayValueAsText(jobType).ToString(), *folkName);
		interactiveComponent->SetOwnerNameText(FText::FromString(ownerNameStr));

		switch (jobType)
		{
			case EFolkJobType::Unemployed:
				interactiveComponent->SetInteractionNameText(FText::FromString("Employ"));
				break;
			case EFolkJobType::TransitioningToIdle:
				interactiveComponent->SetInteractionNameText(FText::FromString("..."));
				break;
			case EFolkJobType::TransitioningToUnemployed:
				interactiveComponent->SetInteractionNameText(FText::FromString("..."));
				break;

			case EFolkJobType::Idle:
				interactiveComponent->SetInteractionNameText(FText::FromString("Unemploy"));
				break;
			case EFolkJobType::TransitioningToJob:
				interactiveComponent->SetInteractionNameText(FText::FromString("..."));
				break;

			case EFolkJobType::Blacksmith:
				interactiveComponent->SetInteractionNameText(FText::FromString(""));
				break;
			case EFolkJobType::Crafter:
				interactiveComponent->SetInteractionNameText(FText::FromString(""));
				break;
			case EFolkJobType::Archer:
				interactiveComponent->SetInteractionNameText(FText::FromString("-->"));
				break;
			case EFolkJobType::Soldier:
				interactiveComponent->SetInteractionNameText(FText::FromString("-->"));
				break;
			case EFolkJobType::Farmer:
				interactiveComponent->SetInteractionNameText(FText::FromString(""));
				break;
			case EFolkJobType::Builder:
				interactiveComponent->SetInteractionNameText(FText::FromString("?"));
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
		UpdateJob(EFolkJobType::TransitioningToIdle);
		mover->MoveToActor(targetBuilding);
	}

	if (jobType == EFolkJobType::Idle)
	{
		// TODO: proceed in job component -> jobType = EFolkJobType::TransitioningToUnemployed;
		UpdateJob(EFolkJobType::TransitioningToUnemployed);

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
	}
}

void AFolkCharacterBase::UpdateEnterBuildingArea(const TArray<FName> buildingTags, const bool bAsOccupant)
{
	if (jobType == EFolkJobType::TransitioningToIdle)
	{
		if (buildingTags.Contains("building.bonfire"))
		{
			UpdateJob(EFolkJobType::Idle);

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

			MoveToIdleLocation(); // make space for other folks
		}
	}

	if (jobType == EFolkJobType::TransitioningToJob)
	{
		if (buildingTags.Contains("building.workshop"))
		{
			UpdateJob(bAsOccupant ? EFolkJobType::Crafter : EFolkJobType::Builder);
		}

		if (buildingTags.Contains("building.blacksmith"))
		{
			UpdateJob(bAsOccupant ? EFolkJobType::Blacksmith : EFolkJobType::Archer);
		}
	}
}

void AFolkCharacterBase::UpdateLeaveBuildingArea(const TArray<FName> buildingTags)
{
}

void AFolkCharacterBase::RequestComeToBuilding(AActor* buildingActor, const bool bAsOccupant)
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
		UpdateJob(EFolkJobType::TransitioningToJob);

		if (bAsOccupant)
		{
			occupiedBuilding = buildingActor;
		}
		else
		{
			occupiedBuilding = nullptr;
		}

		mover->MoveToLocation(buildingActor->GetActorLocation() + FVector(75, 75, 0), 125.f);
	}

}

void AFolkCharacterBase::RequestLeaveToBuilding(AActor* buildingActor)
{
}

void AFolkCharacterBase::MoveToIdleLocation()
{
	GetWorld()->GetTimerManager().SetTimer(
		moveToIdleLocationTimerHandle,
		FTimerDelegate::CreateUObject(this, &ThisClass::OnMoveToIdleLocation),
		1.f,
		false);
}

void AFolkCharacterBase::GrantEquipItem(ATC_EquipItem* itemToEquipActor)
{
	FAttachmentTransformRules attachRules(EAttachmentRule::SnapToTarget, EAttachmentRule::SnapToTarget, EAttachmentRule::KeepRelative, false);
	itemToEquipActor->AttachToComponent(GetMesh(), attachRules, FName("Socket_EquipItem"));

	AFolkController* aic = Cast<AFolkController>(GetController());
	if (!aic)
	{
		return;
	}
	aic->SetupBehaviorComponent();
}

AActor* AFolkCharacterBase::GetOccupiedBuildingRefActor()
{
	return occupiedBuilding;
}

FString AFolkCharacterBase::GetPeopleName() const
{
	return folkName;
}

void AFolkCharacterBase::SetPeopleName(const int32 newNameIdx)
{
	const int32 normalizedIdx = newNameIdx % GetDefault<UFolksSettings>()->FolkNames.Num();
	if (GetDefault<UFolksSettings>()->FolkNames.IsValidIndex(normalizedIdx))
	{
		folkName = GetDefault<UFolksSettings>()->FolkNames[normalizedIdx];
	}
}
