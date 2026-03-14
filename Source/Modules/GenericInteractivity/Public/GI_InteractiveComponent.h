// Copyright @subajat1 2026.

#pragma once

#include "Components/SphereComponent.h"

#include "GI_InteractiveComponent.generated.h"


UCLASS(ClassGroup=(GenericInteractivity), meta=(BlueprintSpawnableComponent))
class GENERICINTERACTIVITY_API UGI_InteractiveComponent : public USphereComponent
{
	GENERATED_BODY()

public:
	UGI_InteractiveComponent();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(EEndPlayReason::Type reason) override;

public:
	void RespondPlayerInteraction();
	
	void SetEnableHighlight(const bool bEnabled) const;
	void SetEnableVicinity(const bool bEnabled) const;

	void SetOwnerNameText(const FText& ownerName) { ownerNameText = ownerName; }
	void SetInteractionNameText(const FText& interactionName) { interactionNameText = interactionName; }

	int32 GetPriority() const { return priority; }
	FText GetOwnerNameText() const { return ownerNameText; }
	FText GetInteractionNameText() const { return interactionNameText; }

	UFUNCTION(BlueprintCallable, BlueprintPure)
	FText BPGetOwnerNameText() const { return GetOwnerNameText(); }

	UFUNCTION(BlueprintCallable, BlueprintPure)
	FText BPGetInteractionNameText() { return GetInteractionNameText(); }

private:
	UPROPERTY(EditDefaultsOnly)
	int32 priority = 1;

	UPROPERTY(EditDefaultsOnly, Category="Interactive")
	FText ownerNameText = FText::FromString(TEXT("UNKNOWN_NAME"));

	UPROPERTY(EditDefaultsOnly, Category="Interactive")
	FText interactionNameText = FText::FromString(TEXT("UNKNOWN_INTERACTION"));
};
