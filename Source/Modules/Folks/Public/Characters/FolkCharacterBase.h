// Copyright @subajat1 2026.

#pragma once

#include "GI_InteractiveInterface.h"
#include "Enums/FolkJobType.h"
#include "GameFramework/Character.h"

#include "FolkCharacterBase.generated.h"

UCLASS()
class FOLKS_API AFolkCharacterBase : public ACharacter, public IGI_InteractiveInterface
{
	GENERATED_BODY()

public:
	AFolkCharacterBase();

public:
	virtual void GetActorEyesViewPoint(FVector& OutLocation, FRotator& OutRotation) const override;
	FName GetEyeSightSocketName() const { return eyeSightSocketName; }
	
private:
	void UpdateInteractiveComponent() const;

public: // IGI_InteractiveInterface
	virtual void ProceedInteractiveRequest() override;

private:
	UPROPERTY(EditDefaultsOnly, Category="FolkCharacterBase - Component")
	FName eyeSightSocketName = NAME_None;

	UPROPERTY(EditDefaultsOnly, Category="FolkCharacterBase - Component")
	TObjectPtr<class UGI_InteractiveComponent> interactiveComponent = nullptr;
	
private:
	UPROPERTY(EditDefaultsOnly, Category="FolkCharacterBase - Job")
	EFolkJobType jobType = EFolkJobType::Unemployed;
};
