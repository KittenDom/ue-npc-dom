// Copyright @subajat1 2026.

#pragma once

#include "GameFramework/Character.h"

#include "FolkCharacterBase.generated.h"

UCLASS()
class FOLKS_API AFolkCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	AFolkCharacterBase();

public:
	virtual void GetActorEyesViewPoint(FVector& OutLocation, FRotator& OutRotation) const override;
	FName GetEyeSightSocketName() const { return eyeSightSocketName; }

private:
	UPROPERTY(EditDefaultsOnly, Category="FolkCharacterBase")
	FName eyeSightSocketName = NAME_None;
};
