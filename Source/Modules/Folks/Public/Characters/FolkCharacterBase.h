// Copyright @subajat1 2026.

#pragma once

#include "GI_InteractiveInterface.h"
#include "TC_BuildingOccupantInterface.h"
#include "TC_KingdomPeopleInterface.h"
#include "Enums/FolkJobType.h"
#include "GameFramework/Character.h"

#include "FolkCharacterBase.generated.h"

UCLASS()
class FOLKS_API AFolkCharacterBase : public ACharacter,
                                     public IGI_InteractiveInterface,
                                     public ITC_BuildingOccupantInterface,
                                     public ITC_KingdomPeopleInterface
{
	GENERATED_BODY()

public:
	AFolkCharacterBase();

public:
	virtual void GetActorEyesViewPoint(FVector& OutLocation, FRotator& OutRotation) const override;
	FName GetEyeSightSocketName() const { return eyeSightSocketName; }

	void UpdateJob(const EFolkJobType newJobType);

private:
	void OnJobPulse();
	void OnMoveToIdleLocation();

	void UpdateInteractiveComponent() const;

	// IGI_InteractiveInterface
public:
	virtual void ProceedInteractiveRequest() override;

	// ITC_BuildingOccupantInterface
public:
	virtual void UpdateEnterBuildingArea(const TArray<FName> buildingTags, const bool bAsOccupant) override;
	virtual void UpdateLeaveBuildingArea(const TArray<FName> buildingTags) override;
	virtual void RequestComeToBuilding(AActor* buildingActor, const bool bAsOccupant) override;
	virtual void RequestLeaveToBuilding(AActor* buildingActor) override;
	virtual void MoveToIdleLocation() override;
	virtual void GrantEquipItem(class ATC_EquipItem* itemToEquipActor);
	virtual AActor* GetOccupiedBuildingRefActor() override;

	// ITC_KingdomPeopleInterface
public:
	virtual bool IsIdle() const override { return jobType == EFolkJobType::Idle; }
	virtual FString GetPeopleName() const override;
	virtual void SetPeopleName(const int32 newNameIdx) override;

private:
	UPROPERTY(EditDefaultsOnly, Category="FolkCharacterBase - Component")
	FName eyeSightSocketName = NAME_None;

	UPROPERTY(EditDefaultsOnly, Category="FolkCharacterBase - Component")
	TObjectPtr<class UGI_InteractiveComponent> interactiveComponent = nullptr;

private:
	UPROPERTY(EditDefaultsOnly, Category="FolkCharacterBase - Job")
	EFolkJobType jobType = EFolkJobType::Unemployed;

	UPROPERTY(EditDefaultsOnly, Category="FolkCharacterBase - Job")
	AActor* occupiedBuilding = nullptr;

	FTimerHandle jobPulseTimerHandle;
	FTimerHandle moveToIdleLocationTimerHandle;

	UPROPERTY(EditDefaultsOnly, Category="FolkCharacterBase - Job")
	FString folkName = TEXT("noname");

#if WITH_EDITORONLY_DATA // debugs
	UPROPERTY(VisibleAnywhere, Category="Debug", meta=(AllowPrivateAccess=true))
	FString jobHistory = TEXT("");
#endif
};
