// Copyright @subajat1 2026.

#pragma once

#include "Abilities/GameplayAbility.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"

#include "GA_Fishing.generated.h"

UCLASS()
class UGA_Fishing : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UGA_Fishing();

public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	                             const FGameplayAbilityActorInfo* ActorInfo,
	                             const FGameplayAbilityActivationInfo ActivationInfo,
	                             const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle,
	                        const FGameplayAbilityActorInfo* ActorInfo,
	                        const FGameplayAbilityActivationInfo ActivationInfo,
	                        bool bReplicateEndAbility, bool bWasCancelled) override;

private:
	UFUNCTION()
	void OnFishCaught(FGameplayEventData Payload);
	
private:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class ABaitActor> BaitClass;

	ABaitActor* SpawnedBait = nullptr;
};
