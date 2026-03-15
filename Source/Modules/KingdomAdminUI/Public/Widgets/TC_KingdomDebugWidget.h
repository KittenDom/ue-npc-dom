// Copyright @subajat1 2026.

#pragma once

#include "Blueprint/UserWidget.h"

#include "TC_KingdomDebugWidget.generated.h"

/**
 * 
 */
UCLASS()
class KINGDOMADMINUI_API UTC_KingdomDebugWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
private:
	UPROPERTY(EditDefaultsOnly, meta=(BindWidgetOptional))
	TObjectPtr<class UTextBlock> idlePeopleNumText = nullptr;
};
