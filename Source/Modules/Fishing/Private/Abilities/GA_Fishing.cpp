// Copyright @subajat1 2026.


#include "GA_Fishing.h"

#include "AbilitySystemComponent.h"
#include "BaitActor.h"
#include "FishActor.h"
#include "TC_FishingComponent.h"
#include "GameFramework/Character.h"

UGA_Fishing::UGA_Fishing()
{
}

void UGA_Fishing::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	ACharacter* Player = Cast<ACharacter>(ActorInfo->AvatarActor.Get());
	if (!Player || !BaitClass)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UAbilitySystemComponent* asc = Player->FindComponentByClass<UAbilitySystemComponent>();
	if (!asc)
	{
		return;
	}

	// Spawn bait in front of player
	const FVector baitSpawnLoc = Player->GetActorLocation() + Player->GetActorForwardVector() * 200.f;
	SpawnedBait = GetWorld()->SpawnActor<ABaitActor>(BaitClass, baitSpawnLoc, FRotator::ZeroRotator);
	if (SpawnedBait)
	{
		DrawDebugSphere(GetWorld(), baitSpawnLoc, 20.f, 6, FColor::Purple, false, 3.f, 0, 3);
		SpawnedBait->OwningASC = asc;
	}

	// Wait for the fish to send Event.FishCaught
	UAbilityTask_WaitGameplayEvent* WaitTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this,
		FGameplayTag::RequestGameplayTag("Event.FishCaught"));
	WaitTask->EventReceived.AddDynamic(this, &UGA_Fishing::OnFishCaught);
	WaitTask->ReadyForActivation();
}

void UGA_Fishing::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (SpawnedBait)
	{
		SpawnedBait->Destroy();
		SpawnedBait = nullptr;
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UGA_Fishing::OnFishCaught(FGameplayEventData Payload)
{
	AActor* Avatar = GetAbilitySystemComponentFromActorInfo()->GetAvatarActor();
	UTC_FishingComponent* FC = Avatar->FindComponentByClass<UTC_FishingComponent>();
	const AFishActor* Fish = Cast<AFishActor>(Payload.OptionalObject);

	if (FC && Fish)
	{
		FFishData Data;
		Data.FishName = Fish->FishName;
		FC->AddFishToInventory(Data); // component owns inventory, not character
		// Fish->Destroy();
	}

	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);

}
