// Copyright @subajat1 2026.


#include "TC_BuildingBase.h"

#include "GI_InteractiveComponent.h"
#include "TC_BuildingAdmin.h"
#include "TC_BuildingOccupantInterface.h"
#include "TC_BuildingSettings.h"
#include "TC_KingdomAdminSystem.h"
#include "Components/SphereComponent.h"
#include "Enums/TC_BuildingState.h"
#include "Enums/TC_BuildingType.h"
#include "GameFramework/Character.h"


ATC_BuildingBase::ATC_BuildingBase()
{
	PrimaryActorTick.bCanEverTick = false;

	buildingState = ETC_BuildingState::NotReady;

	SetRootComponent(CreateDefaultSubobject<USceneComponent>("Root"));

	area = CreateDefaultSubobject<USphereComponent>("Area");
	area->SetupAttachment(RootComponent);
	area->SetSphereRadius(200.f);

	occupantLocationRef = CreateDefaultSubobject<USceneComponent>("occupantLocationRef");
	occupantLocationRef->SetupAttachment(RootComponent);

	interactiveComponent = CreateDefaultSubobject<UGI_InteractiveComponent>("InteractiveComponent");
	interactiveComponent->SetupAttachment(RootComponent);

}

void ATC_BuildingBase::BeginPlay()
{
	Super::BeginPlay();

	if (area)
	{
		area->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnBuildingAreaBeginOverlap);
		area->OnComponentEndOverlap.AddDynamic(this, &ThisClass::OnBuildingAreaEndOverlap);
	}

	UpdateInteractiveComponent();
}

void ATC_BuildingBase::EndPlay(const EEndPlayReason::Type reason)
{
	Super::EndPlay(reason);
}

void ATC_BuildingBase::ProceedInteractiveRequest()
{
	UE_LOG(LogTemp, Warning, TEXT("Requesting..."));

	const FName buildingTag = Tags.IsValidIndex(0) ? Tags[0] : NAME_None;
	if (buildingTag == NAME_None)
	{
		return;
	}

	if (buildingState == ETC_BuildingState::NotReady)
	{
		// PRODUCTION BUILDING TYPE
		if (GetDefault<UTC_BuildingSettings>()->ProductionBuildingTags.Contains(buildingTag))
		{
			if (occupants.Num() < occupantCapacity) // need to assign an occupant before the building is able to do something
			{
				APawn* idlePeople = GetIdlePawnToEmploy();
				ITC_BuildingOccupantInterface* idlePeopleInt = Cast<ITC_BuildingOccupantInterface>(idlePeople);
				if (!idlePeopleInt)
				{
					return;
				}

				idlePeopleInt->RequestComeToBuilding(this, true);
				occupants.Emplace(idlePeople);
				buildingState = ETC_BuildingState::InProgress;
			}
		}

		// DEFENSE BUILDING TYPE
		if (GetDefault<UTC_BuildingSettings>()->DefenseBuildingTags.Contains(buildingTag))
		{
			UE_LOG(LogTemp, Warning, TEXT("Building requesting... [wip]"));
		}
	}

	if (buildingState == ETC_BuildingState::Ready)
	{
		// PRODUCTION BUILDING TYPE
		if (GetDefault<UTC_BuildingSettings>()->ProductionBuildingTags.Contains(buildingTag))
		{
			TSubclassOf<ATC_EquipItem> equipItemClass = GetDefault<UTC_BuildingSettings>()->BuildingProductMap.FindRef(buildingType);

			if (equipItemClass != nullptr && availEquipItems.Num() < quotaEquipItem && !makeEquipItemTimerHandle.IsValid())
			{
				UE_LOG(LogTemp, Warning, TEXT("WIP... Making Item"));

				GetWorld()->GetTimerManager().SetTimer(
					makeEquipItemTimerHandle,
					FTimerDelegate::CreateUObject(this, &ThisClass::OnMakeEquipItem, equipItemClass),
					2.f,
					false);
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("Can not make item..."));
			}
		}

		// DEFENSE BUILDING TYPE
		if (GetDefault<UTC_BuildingSettings>()->DefenseBuildingTags.Contains(buildingTag))
		{
			UE_LOG(LogTemp, Warning, TEXT("Upgrading... [wip]"));
		}
	}
}

void ATC_BuildingBase::UpdateInteractiveComponent() const
{
	if (interactiveComponent)
	{
		const FString ownerNameStr = FString::Printf(TEXT("%s"), *GetName());
		interactiveComponent->SetOwnerNameText(FText::FromString(ownerNameStr));

		switch (buildingType)
		{
			case EBuildingType::Unknown:
				interactiveComponent->SetInteractionNameText(FText::FromString("???UNKNOWN"));
				break;
			case EBuildingType::Bonfire:
				interactiveComponent->SetInteractionNameText(FText::FromString("Dismiss all...(?)"));
				break;
			case EBuildingType::Castle:
				break;
			case EBuildingType::Blacksmith:
				interactiveComponent->SetInteractionNameText(FText::FromString(FString::Printf(TEXT("%s"), occupants.Num() < occupantCapacity ? TEXT("Activate Blacksmith!") : TEXT("Make a bow!"))));
				break;
			case EBuildingType::Workshop:
				interactiveComponent->SetInteractionNameText(FText::FromString(FString::Printf(TEXT("%s"), occupants.Num() < occupantCapacity ? TEXT("Activate Workshop!") : TEXT("Make a hammer!"))));
				break;
			case EBuildingType::Tower:
				interactiveComponent->SetInteractionNameText(FText::FromString("Upgrade"));
				break;
			case EBuildingType::Farm:
				interactiveComponent->SetInteractionNameText(FText::FromString("Upgrade!!"));
				break;
		}
	}
}

void ATC_BuildingBase::UpdateBuildingInfo(const AActor* overlapActor, const bool uiVisibility) const
{
	if (const APawn* playerPawn = Cast<APawn>(overlapActor))
	{
		if (playerPawn->IsPlayerControlled() && GetWorld())
		{
			if (const UTC_BuildingAdmin* buildingAdmin = GetWorld()->GetSubsystem<UTC_BuildingAdmin>())
			{
				buildingAdmin->UpdateBuildingUIVisibility(this, uiVisibility);
			}
		}
	}
}

APawn* ATC_BuildingBase::GetIdlePawnToEmploy() const
{
	if (!GetWorld())
	{
		return nullptr;
	}

	UTC_KingdomAdminSystem* kingdomAdmin = GetWorld()->GetSubsystem<UTC_KingdomAdminSystem>();
	if (!kingdomAdmin)
	{
		return nullptr;
	}

	return kingdomAdmin->GetRandomIdlePeople();
}

void ATC_BuildingBase::OnBuildingAreaBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComp, int32 otherBodyIndex, bool bFromSweep, const FHitResult& sweepResult)
{
	UpdateBuildingInfo(otherActor, true);

	ITC_BuildingOccupantInterface* occupantInterface = Cast<ITC_BuildingOccupantInterface>(otherActor);
	if (!occupantInterface)
	{
		return;
	}

	const bool bAsOccupant = occupantInterface->GetOccupiedBuildingRefActor() == this;

	occupantInterface->UpdateEnterBuildingArea(Tags, bAsOccupant);

	if (!bOccupiable) // IF building doesn't require Folk to operate e.g. bonfire, castle
	{
		return;
	}

	if (bAsOccupant)
	{
		if (occupants.Contains(otherActor))
		{
			// TODO occupantLocationRef
			buildingState = ETC_BuildingState::Ready;

			if (GetWorld())
			{
				GetWorld()->GetTimerManager().SetTimer(
					occupyDelayTimerHandle,
					FTimerDelegate::CreateUObject(this, &ThisClass::OnOccupiedWithDelay, otherActor),
					2.f,
					false);
			}
		}
	}
	else
	{
		if (availEquipItems.Num() > 0 && buildingState == ETC_BuildingState::Ready)
		{
			if (ACharacter* folkCharacter = Cast<ACharacter>(otherActor))
			{
				ATC_EquipItem* itemToEquip = availEquipItems[0];
				availEquipItems.Remove(itemToEquip);
				
				occupantInterface->GrantEquipItem(itemToEquip);

				
			}
		}
	}

	UpdateInteractiveComponent();
}

void ATC_BuildingBase::OnBuildingAreaEndOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComp, int32 otherBodyIndex)
{
	UpdateBuildingInfo(otherActor, false);

	if (ITC_BuildingOccupantInterface* occupantInterface = Cast<ITC_BuildingOccupantInterface>(otherActor))
	{
		occupantInterface->UpdateLeaveBuildingArea(Tags);
	}
}

void ATC_BuildingBase::OnMakeEquipItem(TSubclassOf<ATC_EquipItem> equipItemClass)
{
	FActorSpawnParameters spawnParams;
	spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	const FVector spawnLoc = GetActorLocation() + FVector(50.f * availEquipItems.Num(), 50.f * availEquipItems.Num(), 100.f);
	if (ATC_EquipItem* spawnedEquipItem = GetWorld()->SpawnActor<ATC_EquipItem>(equipItemClass, spawnLoc, FRotator::ZeroRotator, spawnParams))
	{
		availEquipItems.AddUnique(spawnedEquipItem);

		APawn* idlePeople = GetIdlePawnToEmploy();
		if (ITC_BuildingOccupantInterface* idlePeopleInt = Cast<ITC_BuildingOccupantInterface>(idlePeople))
		{
			idlePeopleInt->RequestComeToBuilding(this, false);
		}
	}

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(makeEquipItemTimerHandle);
	}
}

void ATC_BuildingBase::OnOccupiedWithDelay(AActor* newOccupant)
{
	if (!newOccupant)
	{
		return;
	}

	newOccupant->SetActorLocation(occupantLocationRef->GetComponentLocation());
	newOccupant->SetActorRotation(occupantLocationRef->GetComponentRotation());
	occupyDelayTimerHandle.Invalidate();
}
