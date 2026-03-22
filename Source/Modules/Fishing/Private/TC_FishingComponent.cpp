// Copyright @subajat1 2026.


#include "TC_FishingComponent.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystemComponent.h"

#include "Abilities/GA_Fishing.h"


const FGameplayTag UTC_FishingComponent::RodEquippedTag = FGameplayTag::RequestGameplayTag("State.Equipping.FishingRod");

UTC_FishingComponent::UTC_FishingComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}


void UTC_FishingComponent::BeginPlay()
{
	Super::BeginPlay();
	CachedASC = GetASC();
}


void UTC_FishingComponent::OnEquipRod()
{
	UAbilitySystemComponent* ASC = GetASC();
	if (!ASC || !FishingAbilityClass)
		return;

	// Guard: don't double-grant
	if (IsFishingAbilityGranted())
		return;

	FGameplayAbilitySpec Spec(FishingAbilityClass, 1, INDEX_NONE, GetOwner());
	FishingAbilityHandle = ASC->GiveAbility(Spec);

	ASC->AddLooseGameplayTag(RodEquippedTag);
}

void UTC_FishingComponent::OnUnequipRod()
{
	UAbilitySystemComponent* ASC = GetASC();
	if (!ASC)
		return;

	if (IsFishingAbilityGranted())
	{
		// Cancel the ability if it's currently active before removing it
		ASC->CancelAbilityHandle(FishingAbilityHandle);
		ASC->ClearAbility(FishingAbilityHandle);
		FishingAbilityHandle = FGameplayAbilitySpecHandle(); // reset to invalid
	}

	ASC->RemoveLooseGameplayTag(RodEquippedTag);
}

void UTC_FishingComponent::AddFishToInventory(const FFishData& FishData)
{
	Inventory.Add(FishData);
	// Broadcast a delegate here if UI needs to react
}

bool UTC_FishingComponent::IsFishingAbilityGranted() const
{
	return FishingAbilityHandle.IsValid();
}

UAbilitySystemComponent* UTC_FishingComponent::GetASC() const
{
	if (CachedASC)
		return CachedASC;

	if (const IAbilitySystemInterface* ASCInterface = Cast<IAbilitySystemInterface>(GetOwner()))
	{
		return ASCInterface->GetAbilitySystemComponent();
	}
	return nullptr;
}
