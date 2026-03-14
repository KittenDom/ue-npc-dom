// Copyright @subajat1 2026.

#pragma once

#include "Blueprint/UserWidget.h"

#include "GI_InteractivityWidget.generated.h"

/**
 * 
 */
UCLASS()
class GENERICINTERACTIVITYUI_API UGI_InteractivityWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void OnCurrentInteractiveUpdated(class UGI_InteractiveComponent* updatedInteractiveCmp);
	
private:
	UPROPERTY(EditDefaultsOnly, meta=(BindWidgetOptional))
	TObjectPtr<class UTextBlock> currentInteractiveInteractionText = nullptr;
	
	UPROPERTY(EditDefaultsOnly, meta=(BindWidgetOptional))
	TObjectPtr<class UTextBlock> currentInteractiveOwnerNameText = nullptr;
};
