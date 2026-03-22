// Copyright @subajat1 2026.

#pragma once

#include "Components/ActorComponent.h"
#include "Structs/TC_CommandTicket.h"

#include "TC_CommandTicketComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class COMMANDER_API UTC_CommandTicketComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
	// --- Called by CommandSystem ---

	/** Assign ticket → NPC should AIMoveTo the issuer actor */
	UFUNCTION(BlueprintCallable, Category = "Command System")
	void ReceiveTicket(const FTC_CommandTicket& Ticket);

	/** CommandSystem releases this NPC (building destroyed) → return to Idle */
	UFUNCTION(BlueprintCallable, Category = "Command System")
	void AbandonTicket();

	// --- Called by NPC movement logic (AIMoveTo completion callback) ---

	/** NPC reached destination → calls CommandSystem.ValidateAndFulfillTicket */
	UFUNCTION(BlueprintCallable, Category = "Command System")
	void NotifyArrival();

	// --- Queries ---
	UFUNCTION(BlueprintPure, Category = "Command System")
	bool IsIdle() const { return !CurrentTicket.IsValid(); }

	UFUNCTION(BlueprintPure, Category = "Command System")
	FGuid GetCurrentTicketID() const { return CurrentTicket.TicketID; }

	UFUNCTION(BlueprintPure, Category = "Command System")
	ETC_JobType GetAssignedJob() const { return CurrentTicket.JobType; }

	UFUNCTION(BlueprintPure, Category = "Command System")
	AActor* GetTargetBuilding() const { return CurrentTicket.Issuer.IsValid() ? CurrentTicket.Issuer.Get() : nullptr; }

private:
	UPROPERTY()
	FTC_CommandTicket CurrentTicket;

};
