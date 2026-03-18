// Copyright @subajat1 2026.

#pragma once

#include "AIController.h"

#include "FolkController.generated.h"

UCLASS()
class FOLKS_API AFolkController : public AAIController
{
	GENERATED_BODY()

public:
	AFolkController();

public:
	UFUNCTION(BlueprintCallable, Category = "Folk|Perception")
	void UpdateSightConfig(const float sightRadius, const float loseSightRadius, const float peripheralVisionAngleDegrees);

	UFUNCTION(BlueprintCallable, Category = "Folk|Perception")
	void UpdateHearingConfig(const float hearingRange);

	UFUNCTION(BlueprintCallable, Category = "Folk|Perception")
	void SetPerceptionEnabled(const TSubclassOf<UAISense> senseClass, const bool bEnabled);

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type endPlayReason) override;
	virtual void OnPossess(APawn* inPawn) override;

public:
	void SetupBehaviorComponent();

private:
	void PerceptionComponentInitialSetup();

	// delegate handler functions
private:
	void OnPossessedReinitialization();
	void OnRoutineCheck();
	void OnStartWorking();

	UFUNCTION()
	void OnPerceptionUpdated(const TArray<AActor*>& updatedPerceivedActors);

private:
	UPROPERTY(EditDefaultsOnly, Category="FolkController - Component")
	class UFolkMover* moverComponent = nullptr;

	UPROPERTY(EditDefaultsOnly, Category="FolkController - Component")
	class UFolkBehavior* behaviorComponent = nullptr;

	// Configs
private:
	UPROPERTY(Transient)
	bool bRoutineCheckEnabled = false;

	FTimerHandle onPossessTimerHandle;
	FTimerHandle onCheckTimerHandle;
	FTimerHandle onStartWorkTimerHandle;

	// debug
private:
	UPROPERTY()
	TObjectPtr<AActor> hunt = nullptr;
	
	UPROPERTY()
	bool bIsHunting = false;
};
