// Copyright @subajat1 2026.


#include "TC_BuildingBase.h"

#include "GI_InteractiveComponent.h"
#include "TC_BuildingOccupantInterface.h"
#include "TC_BuildingSettings.h"
#include "TC_KingdomAdminSystem.h"
#include "Components/SphereComponent.h"


ATC_BuildingBase::ATC_BuildingBase()
{
	PrimaryActorTick.bCanEverTick = false;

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

	if (occupants.Num() < occupantCapacity)
	{
		if (!bOccupantOnTheWay) // need to assign an occupant before the building is able to do something
		{
			if (!GetWorld())
			{
				return;
			}

			UTC_KingdomAdminSystem* kingdomAdmin = GetWorld()->GetSubsystem<UTC_KingdomAdminSystem>();
			if (!kingdomAdmin)
			{
				return;
			}

			APawn* idlePeople = kingdomAdmin->GetRandomIdlePeople();
			if (!idlePeople)
			{
				return;
			}

			ITC_BuildingOccupantInterface* idlePeopleInt = Cast<ITC_BuildingOccupantInterface>(idlePeople);
			if (!idlePeopleInt)
			{
				return;
			}

			idlePeopleInt->RequestComeToBuilding(this);
			occupants.Emplace(idlePeople);
			bOccupantOnTheWay = true;
		}
	}
	else
	{
		TSubclassOf<ATC_EquipItem> equipItemClass = GetDefault<UTC_BuildingSettings>()->BuildingProductMap.FindRef(buildingType);

		if (equipItemClass != nullptr && availEquipItems.Num() < quotaEquipItem && !makeEquipItemTimerHandle.IsValid())
		{
			UE_LOG(LogTemp, Warning, TEXT("WIP... Making Item"));

			GetWorld()->GetTimerManager().SetTimer(
				makeEquipItemTimerHandle,
				FTimerDelegate::CreateUObject(this, &ATC_BuildingBase::OnMakeEquipItem, equipItemClass),
				2.f,
				false);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Can not make item..."));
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
				interactiveComponent->SetInteractionNameText(FText::FromString("???"));
				break;
			case EBuildingType::Bonfire:
				interactiveComponent->SetInteractionNameText(FText::FromString("Dismiss all..."));
				break;
			case EBuildingType::Castle:
				break;
			case EBuildingType::Blacksmith:
				interactiveComponent->SetInteractionNameText(FText::FromString(FString::Printf(TEXT("%s"), occupants.Num() < occupantCapacity ? TEXT("Activate Blacksmith!") : TEXT("Make a sword!"))));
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

void ATC_BuildingBase::OnBuildingAreaBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComp, int32 otherBodyIndex, bool bFromSweep, const FHitResult& sweepResult)
{
	if (ITC_BuildingOccupantInterface* occupantInterface = Cast<ITC_BuildingOccupantInterface>(otherActor))
	{
		occupantInterface->UpdateEnterBuildingArea(Tags);

		if (!bOccupiable)
		{
			return;
		}

		if (occupants.Num() < occupantCapacity)
		{
			if (occupantLocationRef)
			{
				otherActor->SetActorLocation(occupantLocationRef->GetComponentLocation());
			}
		}
		else
		{
			// todo: otherActor -> should be dismissed as idle and back to bonfire
		}

		UpdateInteractiveComponent();
	}
}

void ATC_BuildingBase::OnBuildingAreaEndOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComp, int32 otherBodyIndex)
{
	if (ITC_BuildingOccupantInterface* occupantInterface = Cast<ITC_BuildingOccupantInterface>(otherActor))
	{
		occupantInterface->UpdateLeaveBuildingArea(Tags);
	}
}

void ATC_BuildingBase::OnMakeEquipItem(TSubclassOf<class ATC_EquipItem> equipItemClass)
{
	FActorSpawnParameters spawnParams;
	spawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	const FVector spawnLoc = GetActorLocation() + FVector(50.f * availEquipItems.Num(), 50.f * availEquipItems.Num(), 100.f);
	if (ATC_EquipItem* spawned = GetWorld()->SpawnActor<ATC_EquipItem>(equipItemClass, spawnLoc, FRotator::ZeroRotator, spawnParams))
	{
		availEquipItems.AddUnique(spawned);
	}

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().ClearTimer(makeEquipItemTimerHandle);
	}
}
