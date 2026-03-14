// Copyright @subajat1 2026.


#include "GI_InteractivityWidget.h"

#include "GI_InteractiveComponent.h"
#include "GI_PlayerInteractionManager.h"
#include "Components/TextBlock.h"

void UGI_InteractivityWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (!GetWorld())
	{
		return;;
	}

	const APlayerController* pc = GetWorld()->GetFirstPlayerController();
	if (!pc)
	{
		return;
	}

	if (!pc->GetPawn())
	{
		return;
	}

	UGI_PlayerInteractionManager* interactionManager = pc->GetPawn()->FindComponentByClass<UGI_PlayerInteractionManager>();
	if (!interactionManager)
	{
		return;
	}

	interactionManager->OnCurrentInteractiveUpdated.AddDynamic(this, &UGI_InteractivityWidget::OnCurrentInteractiveUpdated);
}

void UGI_InteractivityWidget::NativeDestruct()
{
	Super::NativeDestruct();
}

void UGI_InteractivityWidget::OnCurrentInteractiveUpdated(UGI_InteractiveComponent* updatedInteractiveCmp)
{
	if (currentInteractiveInteractionText)
	{
		const FString interactionTextStr = updatedInteractiveCmp == nullptr ? FString::Printf(TEXT("[...]")) : FString::Printf(TEXT("[E] %s"), *updatedInteractiveCmp->GetInteractionNameText().ToString());
		currentInteractiveInteractionText->SetText(FText::FromString(interactionTextStr));
	}

	if (currentInteractiveOwnerNameText)
	{
		currentInteractiveOwnerNameText->SetText(updatedInteractiveCmp == nullptr ? FText() : updatedInteractiveCmp->GetOwnerNameText());
	}
}
