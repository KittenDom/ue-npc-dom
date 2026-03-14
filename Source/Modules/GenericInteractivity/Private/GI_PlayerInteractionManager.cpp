// Copyright @subajat1 2026.


#include "GI_PlayerInteractionManager.h"

#include "GI_InteractiveComponent.h"


UGI_PlayerInteractionManager::UGI_PlayerInteractionManager()
{
	PrimaryComponentTick.bCanEverTick = false;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	PrimaryComponentTick.TickInterval = 0.2f;

#if WITH_EDITOR
	SetHiddenInGame(false);
#endif
}


void UGI_PlayerInteractionManager::BeginPlay()
{
	Super::BeginPlay();

	OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnBeginOverlap);
	OnComponentEndOverlap.AddDynamic(this, &ThisClass::OnEndOverlap);
}

void UGI_PlayerInteractionManager::EndPlay(EEndPlayReason::Type reason)
{
	OnComponentBeginOverlap.RemoveAll(this);
	OnComponentEndOverlap.RemoveAll(this);

	Super::EndPlay(reason);
}

void UGI_PlayerInteractionManager::TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* thisTickFunction)
{
	Super::TickComponent(deltaTime, tickType, thisTickFunction);

	CheckInteractiveList();
}

void UGI_PlayerInteractionManager::StartInteraction()
{
	UE_LOG(LogTemp, Warning, TEXT("%hs | Current interactive [component]: %s"), __FUNCTION__, currentInteractive ? *currentInteractive->GetName() : TEXT("nullptr"));

	if (currentInteractive && currentInteractive->GetOwner())
	{
		UE_LOG(LogTemp, Warning, TEXT("%hs | Current interactive [owner]: %s"), __FUNCTION__, *currentInteractive->GetOwner()->GetName());
		
		currentInteractive->RespondPlayerInteraction();
	}
}

void UGI_PlayerInteractionManager::AddInteractiveToCheck(UGI_InteractiveComponent* inInteractive)
{
	if (!IsValid(inInteractive))
	{
		return;
	}

	interactiveList.Emplace(inInteractive);
	if (interactiveList.Num() > 1)
	{
		SetComponentTickEnabled(true);
	}
	else
	{
		UpdateCurrentInteractive(inInteractive);
	}
}

void UGI_PlayerInteractionManager::RemoveInteractive(UGI_InteractiveComponent* inInteractive)
{
	if (!inInteractive)
	{
		return;
	}

	if (inInteractive == currentInteractive)
	{
		InvalidateCurrentInteractive();
	}

	interactiveList.RemoveAll([inInteractive](const TWeakObjectPtr<UGI_InteractiveComponent> interactive)
	{
		if (!interactive.IsValid())
		{
			return true;
		}
		if (interactive.Get() == inInteractive)
		{
			return true;
		}
		return false;
	});

	if (interactiveList.Num() <= 1)
	{
		SetComponentTickEnabled(false);

		if (interactiveList.IsValidIndex(0)) // ?
		{
			UpdateCurrentInteractive(inInteractive);
		}
	}

	inInteractive->SetEnableHighlight(false); // disable effects
}

void UGI_PlayerInteractionManager::UpdateCurrentInteractive(UGI_InteractiveComponent* inInteractive)
{
	if (!inInteractive)
	{
		InvalidateCurrentInteractive();
		return;
	}

	currentInteractive = inInteractive;
	OnInteractiveListUpdatedDelegate.Broadcast();
	OnCurrentInteractiveUpdated.Broadcast(inInteractive);

	currentInteractive->SetEnableHighlight(true); // enable effects
}

void UGI_PlayerInteractionManager::InvalidateCurrentInteractive()
{
	if (!IsValid(currentInteractive))
	{
		return;
	}

	currentInteractive = nullptr;
	OnInteractiveListUpdatedDelegate.Broadcast();
	OnCurrentInteractiveUpdated.Broadcast(nullptr);
}

void UGI_PlayerInteractionManager::CheckInteractiveList()
{
	if (interactiveList.Num() < 2)
	{
		if (interactiveList.IsValidIndex(0) && interactiveList[0].IsValid() && interactiveList[0].Get() != currentInteractive)
		{
			currentInteractive = interactiveList[0].Get();
			OnCurrentInteractiveUpdated.Broadcast(currentInteractive);
		}
		return;
	}

	TArray<TWeakObjectPtr<UGI_InteractiveComponent>> validInteractiveList = interactiveList.FilterByPredicate([](const TWeakObjectPtr<UGI_InteractiveComponent> interactive)
	{
		if (!interactive.IsValid())
		{
			return false;
		}
		if (interactive->HasAnyFlags(RF_BeginDestroyed))
		{
			return false;
		}
		return interactive.Get()->GetPriority() > 0;
	});

	if (validInteractiveList.Num() == 0)
	{
		return;
	}

	validInteractiveList.Sort([this](const TWeakObjectPtr<UGI_InteractiveComponent> interactiveL, const TWeakObjectPtr<UGI_InteractiveComponent> interactiveR)
	{
		const float distL = GetOwner()->GetDistanceTo(interactiveL.Get()->GetOwner());
		const float calcDistL = interactiveL->GetPriority() + 1 > 0 ? distL / interactiveL->GetPriority() + 1 : INT32_MAX;

		const float distR = GetOwner()->GetDistanceTo(interactiveR.Get()->GetOwner());
		const float calcDistR = interactiveR->GetPriority() + 1 > 0 ? distR / interactiveR->GetPriority() + 1 : INT32_MAX;

		return calcDistL > calcDistR;
	});

	bool bUpdateRequired = false;
	if (!IsValid(currentInteractive) || validInteractiveList[0].Get() != currentInteractive)
	{
		bUpdateRequired = true;
	}
	if (bUpdateRequired)
	{
		UpdateCurrentInteractive(validInteractiveList[0].Get());
	}
}

void UGI_PlayerInteractionManager::OnBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComp, int32 otherBodyIndex, bool bFromSweep, const FHitResult& sweepResult)
{
	UGI_InteractiveComponent* interactive = Cast<UGI_InteractiveComponent>(otherComp);
	if (!interactive)
	{
		return;
	}
	UE_LOG(LogTemp, Log, TEXT("%s _of_ %s | %hs"), *interactive->GetName(), interactive->GetOwner() ? *interactive->GetOwner()->GetName() : TEXT("null"), __FUNCTION__);
	AddInteractiveToCheck(interactive);
}

void UGI_PlayerInteractionManager::OnEndOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComp, int32 otherBodyIndex)
{
	UGI_InteractiveComponent* interactive = Cast<UGI_InteractiveComponent>(otherComp);
	if (!interactive)
	{
		return;
	}
	UE_LOG(LogTemp, Log, TEXT("%s _of_ %s | %hs"), *interactive->GetName(), interactive->GetOwner() ? *interactive->GetOwner()->GetName() : TEXT("null"), __FUNCTION__);
	RemoveInteractive(interactive);
}
