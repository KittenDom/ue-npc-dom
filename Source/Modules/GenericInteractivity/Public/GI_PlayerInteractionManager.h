// Copyright @subajat1 2026.

#pragma once

#include "GI_Delegates.h"
#include "Components/SphereComponent.h"

#include "GI_PlayerInteractionManager.generated.h"


UCLASS(ClassGroup=(GenericInteractivity), meta=(BlueprintSpawnableComponent))
class GENERICINTERACTIVITY_API UGI_PlayerInteractionManager : public USphereComponent
{
	GENERATED_BODY()

public:
	UGI_PlayerInteractionManager();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(EEndPlayReason::Type reason) override;

public:
	virtual void TickComponent(float deltaTime, ELevelTick tickType, FActorComponentTickFunction* thisTickFunction) override;

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCurrentInteractiveUpdatedSignature, class UGI_InteractiveComponent*, updatedInteractiveCmp);

	UPROPERTY(BlueprintAssignable)
	FOnCurrentInteractiveUpdatedSignature OnCurrentInteractiveUpdated;

	FGI_OnInteractiveListUpdatedSignature OnInteractiveListUpdatedDelegate;

public:
	UFUNCTION(BlueprintCallable)
	void StartInteraction();

	UFUNCTION(BlueprintCallable)
	UGI_InteractiveComponent* GetCurrentInteractive() const { return currentInteractive; }

private:
	void AddInteractiveToCheck(UGI_InteractiveComponent* inInteractive);
	void RemoveInteractive(UGI_InteractiveComponent* inInteractive);
	void UpdateCurrentInteractive(UGI_InteractiveComponent* inInteractive);
	void InvalidateCurrentInteractive();
	void CheckInteractiveList();

private:
	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComp, int32 otherBodyIndex, bool bFromSweep, const FHitResult& sweepResult);
	UFUNCTION()
	void OnEndOverlap(UPrimitiveComponent* overlappedComponent, AActor* otherActor, UPrimitiveComponent* otherComp, int32 otherBodyIndex);

private:
	UPROPERTY(Transient)
	TObjectPtr<UGI_InteractiveComponent> currentInteractive = nullptr;

	TArray<TWeakObjectPtr<UGI_InteractiveComponent>> interactiveList;
};
