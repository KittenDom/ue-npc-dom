// Copyright @subajat1 2026.


#include "GI_InteractiveComponent.h"

#include "GI_InteractiveInterface.h"
#include "GI_InteractivitySettings.h"


UGI_InteractiveComponent::UGI_InteractiveComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

#if WITH_EDITOR
	SetHiddenInGame(false);
#endif
}


void UGI_InteractiveComponent::BeginPlay()
{
	Super::BeginPlay();

	const FString ownerNameStr = FString::Printf(TEXT("%s"), GetOwner() ? *GetOwner()->GetName() : TEXT("null"));
	ownerNameText = FText::FromString(ownerNameStr);
}

void UGI_InteractiveComponent::EndPlay(EEndPlayReason::Type reason)
{
	Super::EndPlay(reason);
}

void UGI_InteractiveComponent::RespondPlayerInteraction()
{
	UE_LOG(LogTemp, Warning, TEXT("%hs | RESPOND"), __FUNCTION__);

	if (!GetOwner())
	{
		return;
	}

	IGI_InteractiveInterface* interactiveInterface = Cast<IGI_InteractiveInterface>(GetOwner());
	if (!interactiveInterface)
	{
		return;
	}

	interactiveInterface->ProceedInteractiveRequest();
}

void UGI_InteractiveComponent::SetEnableHighlight(const bool bEnabled) const
{
	TInlineComponentArray<UMeshComponent*> meshComponents;
	GetOwner()->GetComponents(meshComponents);
	for (UMeshComponent* meshCmp : meshComponents)
	{
		if (meshCmp)
		{
			meshCmp->SetOverlayMaterial(bEnabled ? GetDefault<UGI_InteractivitySettings>()->highlightMaterial.LoadSynchronous() : nullptr);
		}
	}
}

void UGI_InteractiveComponent::SetEnableVicinity(const bool bEnabled) const
{
	TInlineComponentArray<UMeshComponent*> meshComponents;
	GetOwner()->GetComponents(meshComponents);
	for (UMeshComponent* meshCmp : meshComponents)
	{
		if (meshCmp)
		{
			meshCmp->SetOverlayMaterial(bEnabled ? GetDefault<UGI_InteractivitySettings>()->vicinityMaterial.LoadSynchronous() : nullptr);
		}
	}
}
