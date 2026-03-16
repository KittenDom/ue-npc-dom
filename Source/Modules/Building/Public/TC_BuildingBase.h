// Copyright @subajat1 2026.

#pragma once

#include "GI_InteractiveInterface.h"
#include "GameFramework/Actor.h"

#include "TC_BuildingBase.generated.h"

enum class EBuildingType : uint8;
enum class ETC_BuildingState : uint8;

UCLASS()
class BUILDING_API ATC_BuildingBase : public AActor, public IGI_InteractiveInterface
{
	GENERATED_BODY()

public:
	ATC_BuildingBase();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type reason) override;

	// IGI_InteractiveInterface
public:
	virtual void ProceedInteractiveRequest() override;

public:
	EBuildingType GetBuildingType() const { return buildingType; }
	ETC_BuildingState GetBuildingState() const { return buildingState; }

private:
	void UpdateInteractiveComponent() const;
	void UpdateBuildingInfo(const AActor* overlapActor, const bool uiVisibility) const;

	APawn* GetIdlePawnToEmploy() const;

private:
	UFUNCTION()
	void OnBuildingAreaBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComp, int32 otherBodyIndex, bool bFromSweep, const FHitResult& sweepResult);
	UFUNCTION()
	void OnBuildingAreaEndOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComp, int32 otherBodyIndex);


	void OnMakeEquipItem(TSubclassOf<class ATC_EquipItem> equipItemClass);
	void OnOccupiedWithDelay(AActor* newOccupant);

private:
	UPROPERTY(EditDefaultsOnly, Category="Component")
	TObjectPtr<class USphereComponent> area = nullptr;

	UPROPERTY(EditDefaultsOnly, Category="Building - Occupant")
	TObjectPtr<USceneComponent> occupantLocationRef = nullptr;

	UPROPERTY(EditDefaultsOnly, Category="Component")
	TObjectPtr<class UGI_InteractiveComponent> interactiveComponent = nullptr;

	// Produced EquipItem
private:
	UPROPERTY(EditDefaultsOnly, Category="EquipItem")
	TArray<ATC_EquipItem*> availEquipItems;

	UPROPERTY(EditDefaultsOnly, Category="EquipItem")
	int32 quotaEquipItem = 3;

	FTimerHandle occupyDelayTimerHandle;
	FTimerHandle makeEquipItemTimerHandle;

private:
	UPROPERTY(EditDefaultsOnly, Category="Building")
	bool bIsUpgradeable = true;

	UPROPERTY(EditDefaultsOnly, Category="Building")
	EBuildingType buildingType;

	UPROPERTY(EditDefaultsOnly, Category="Building - Occupant")
	bool bOccupiable = true;

	UPROPERTY(EditDefaultsOnly, Category="Building - Occupant")
	bool bIsReadyToOccupy = false;

	UPROPERTY(EditDefaultsOnly, Category="Building - Occupant")
	TArray<TWeakObjectPtr<AActor>> occupants;

	UPROPERTY(EditDefaultsOnly, Category="Building - Occupant")
	int32 occupantCapacity = 1;

	UPROPERTY(VisibleAnywhere, Category="Building - Occupant")
	ETC_BuildingState buildingState;
};
