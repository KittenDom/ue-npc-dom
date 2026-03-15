// Copyright @subajat1 2026.

#pragma once


#include "TC_BuildingBase.h"
#include "Blueprint/UserWidget.h"

#include "TC_BuildingWidget.generated.h"

/**
 * 
 */
UCLASS()
class BUILDINGUI_API UTC_BuildingWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
private:
	void OnBuildingUIVisibilityChanged(const ATC_BuildingBase* building, const bool bIsVisible);
	
private:
	UPROPERTY(EditDefaultsOnly, meta=(BindWidgetOptional))
	TObjectPtr<class UVerticalBox> mainBox = nullptr;
	
	UPROPERTY(EditDefaultsOnly, meta=(BindWidgetOptional))
	TObjectPtr<class UTextBlock> buildingInfoText = nullptr;
};
