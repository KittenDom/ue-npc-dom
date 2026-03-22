// Copyright @subajat1 2026.


#include "BaitActor.h"

#include "AbilitySystemComponent.h"
#include "Abilities/FishActor.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "Components/SphereComponent.h"

void ABaitActor::BeginPlay()
{
	Super::BeginPlay();
	OverlapSphere->OnComponentBeginOverlap.AddDynamic(this, &ABaitActor::OnOverlapBegin);
}

void ABaitActor::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AFishActor* Fish = Cast<AFishActor>(OtherActor);
	if (!Fish || !OwningASC)
		return;

	// Tell the fish to play its catch montage
	Fish->PlayCatchMontage();

	// Fire the gameplay event back to the ability
	FGameplayEventData EventData;
	EventData.OptionalObject = Fish; // carry fish ref so ability can add to inventory

	FGameplayTag CaughtTag = FGameplayTag::RequestGameplayTag("Event.FishCaught");
	OwningASC->HandleGameplayEvent(CaughtTag, &EventData);
}
