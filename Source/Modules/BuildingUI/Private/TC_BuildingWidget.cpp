// Copyright @subajat1 2026.


#include "TC_BuildingWidget.h"

#include "TC_BuildingAdmin.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"

void UTC_BuildingWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (const UWorld* world = GetWorld())
	{
		if (UTC_BuildingAdmin* buildingAdmin = world->GetSubsystem<UTC_BuildingAdmin>())
		{
			buildingAdmin->BuildingUIVisibilityChanged.AddUObject(this, &UTC_BuildingWidget::OnBuildingUIVisibilityChanged);
			OnBuildingUIVisibilityChanged(nullptr, false);
		}
	}
}

void UTC_BuildingWidget::NativeDestruct()
{
	Super::NativeDestruct();
}

void UTC_BuildingWidget::OnBuildingUIVisibilityChanged(const ATC_BuildingBase* building, const bool bIsVisible)
{
	mainBox.Get()->SetVisibility(bIsVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);

	if (!bIsVisible)
	{
		return;
	}
	if (!building)
	{
		return;
	}

	const FString buildingInfoStr = FString::Printf(TEXT("%s [ %s ]"), *UEnum::GetDisplayValueAsText(building->GetBuildingType()).ToString(), *UEnum::GetDisplayValueAsText(building->GetBuildingState()).ToString());
	buildingInfoText.Get()->SetText(FText::FromString(buildingInfoStr));
}
