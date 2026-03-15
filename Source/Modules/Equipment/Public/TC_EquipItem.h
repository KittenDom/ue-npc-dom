// Copyright @subajat1 2026.

#pragma once

#include "GameFramework/Actor.h"

#include "TC_EquipItem.generated.h"

UCLASS()
class EQUIPMENT_API ATC_EquipItem : public AActor
{
	GENERATED_BODY()

public:
	ATC_EquipItem();

protected:
	virtual void BeginPlay() override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category="EquipItem")
	UStaticMeshComponent* itemMesh = nullptr;
};
