// Copyright @subajat1 2026.

#pragma once

#include "GameplayTagContainer.h"
#include "GameplayAbilitySpec.h"
#include "Components/ActorComponent.h"

#include "TC_FishingComponent.generated.h"

class UAbilitySystemComponent;

USTRUCT(BlueprintType)
struct FFishData
{
	GENERATED_BODY()
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	FName FishName;
};


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class FISHING_API UTC_FishingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UTC_FishingComponent();

protected:
	virtual void BeginPlay() override;

public:
	// Called by FishingRodActor when equipped / unequipped
	UFUNCTION(BlueprintCallable)
	void OnEquipRod();
	UFUNCTION(BlueprintCallable)
	void OnUnequipRod();

	UFUNCTION(BlueprintCallable)
	void AddFishToInventory(const FFishData& FishData);

	UFUNCTION(BlueprintPure)
	bool IsFishingAbilityGranted() const;

private:
	UAbilitySystemComponent* GetASC() const;

private:
	UPROPERTY(BlueprintReadOnly, meta=(AllowPrivateAccess=true))
	TArray<FFishData> Inventory;

	// Set this in BP or via constructor defaults
	UPROPERTY(EditDefaultsOnly, Category="Fishing")
	TSubclassOf<class UGA_Fishing> FishingAbilityClass;

	// Cached so we don't call GetAbilitySystemComponent() every frame
	UPROPERTY()
	UAbilitySystemComponent* CachedASC;

	FGameplayAbilitySpecHandle FishingAbilityHandle;

	static const FGameplayTag RodEquippedTag;


};
