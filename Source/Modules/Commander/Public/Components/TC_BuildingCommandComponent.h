// Copyright @subajat1 2026.

#pragma once

#include "Components/ActorComponent.h"
#include "Enums/TC_JobType.h"
#include "Enums/TC_TicketPriority.h"

#include "TC_BuildingCommandComponent.generated.h"


UENUM(BlueprintType)
enum class ETC_BuildingCommandState : uint8
{
	Active, // Accepting and issuing worker requests normally
	OptedOut // Retry budget exhausted — no new requests until manually reset
};


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class COMMANDER_API UTC_BuildingCommandComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UTC_BuildingCommandComponent();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type reason) override;

public:
	// --- Player interaction entry point ---
	UFUNCTION(BlueprintCallable, Category = "Command System")
	void RequestWorkers(); // Issues tickets for all open slots

	// --- Called by CommandSystem ---
	UFUNCTION(BlueprintCallable, Category = "Command System")
	void OnWorkerArrived(AActor* Worker, const FGuid& TicketID);

	UFUNCTION(BlueprintCallable, Category = "Command System")
	void OnWorkerRequestFailed(const FGuid& TicketID);

	// --- Queries ---
	UFUNCTION(BlueprintPure, Category = "Command System")
	int32 GetOpenSlots() const { return MaxOccupants - ActiveTicketIDs.Num(); }

	UFUNCTION(BlueprintPure, Category = "Command System")
	bool IsFull() const { return GetOpenSlots() <= 0; }

	// NEW: called by CommandSystem when a ticket fails and building budget is hit
	UFUNCTION(BlueprintCallable, Category = "Command System")
	void OnOptOut();

	// NEW: player or admin manually resets the building back to Active
	UFUNCTION(BlueprintCallable, Category = "Command System")
	void ResetRetryBudget();

	// NEW: increment building retry count, return true if still under budget
	bool ConsumeRetry();

private:
	void RemoveTicket(const FGuid& TicketID);


	// --- Config ---
private:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command System", meta=(AllowPrivateAccess=true))
	int32 MaxOccupants = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command System", meta=(AllowPrivateAccess=true))
	ETC_JobType RequiredJob = ETC_JobType::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command System", meta=(AllowPrivateAccess=true))
	ETC_TicketPriority TicketPriority = ETC_TicketPriority::SlightlyImportant;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command System", meta=(AllowPrivateAccess=true))
	float WorkerSearchRadius = 2000.f;

private:
	// One entry per active or pending ticket (max = MaxOccupants)
	UPROPERTY()
	TArray<FGuid> ActiveTicketIDs;

	// NEW: building-level retry budget (shared across all slots)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command System", meta=(AllowPrivateAccess=true))
	int32 MaxBuildingRetries = 6;

	UPROPERTY(BlueprintReadOnly, Category = "Command System", meta=(AllowPrivateAccess=true))
	int32 BuildingRetryCount = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Command System", meta=(AllowPrivateAccess=true))
	ETC_BuildingCommandState CommandState = ETC_BuildingCommandState::Active;

};
