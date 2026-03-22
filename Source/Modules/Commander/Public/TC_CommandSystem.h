// Copyright @subajat1 2026.

#pragma once

#include "Subsystems/WorldSubsystem.h"

#include "Structs/TC_CommandTicket.h"

#include "TC_CommandSystem.generated.h"

enum class ETC_TicketPriority : uint8;
enum class ETC_JobType : uint8;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTicketStateChanged, const FTC_CommandTicket&, Ticket);


/**
 * 
 */
UCLASS()
class COMMANDER_API UTC_CommandSystem : public UWorldSubsystem, public FTickableGameObject
{
	GENERATED_BODY()

public:
	// --- Delegates ---
	UPROPERTY(BlueprintAssignable)
	FOnTicketStateChanged OnTicketIssued;
	UPROPERTY(BlueprintAssignable)
	FOnTicketStateChanged OnTicketFulfilled;
	UPROPERTY(BlueprintAssignable)
	FOnTicketStateChanged OnTicketFailed;
	UPROPERTY(BlueprintAssignable)
	FOnTicketStateChanged OnTicketCancelled;

protected:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// --- FTickableGameObject (for PendingQueue flush) ---
public:
	virtual void Tick(float DeltaTime) override;
	virtual bool IsTickable() const override { return true; }
	virtual TStatId GetStatId() const override;

public:
	// --- Called by BuildingCommandComponent ---

	/** Issue one ticket per open occupant slot. Returns generated TicketID. */
	UFUNCTION(BlueprintCallable, Category = "Command System")
	FGuid RequestWorker(AActor* Issuer, ETC_JobType JobType, ETC_TicketPriority Priority, float SearchRadius);

	/** Building destroyed — cancel all its tickets, release NPCs */
	UFUNCTION(BlueprintCallable, Category = "Command System")
	void OnIssuerDestroyed(AActor* Issuer);

	// --- Called by CommandTicketComponent (NPC) ---

	/** NPC died or became unavailable — attempt retry or fail ticket */
	UFUNCTION(BlueprintCallable, Category = "Command System")
	void OnReceiverLost(const FGuid& TicketID);

	/** NPC arrived at building — validate ticket, transition to Fulfilled */
	UFUNCTION(BlueprintCallable, Category = "Command System")
	bool ValidateAndFulfillTicket(const FGuid& TicketID, AActor* ArrivingNPC);

	// --- Query ---
	UFUNCTION(BlueprintPure, Category = "Command System")
	bool GetTicket(const FGuid& TicketID, FTC_CommandTicket& OutTicket) const;
	
	// NEW: game over — dismiss all occupants, suppress bonfire move
	UFUNCTION(BlueprintCallable, Category = "Command System")
	void DismissAllOccupants();

private:
	TArray<AActor*> FindIdleNPCsNearby(AActor* Issuer, float Radius) const;
	void AssignTicketToNPC(FTC_CommandTicket& Ticket, AActor* NPC);
	void TryAssignOrQueue(FTC_CommandTicket& Ticket, float SearchRadius);
	void RetryOrFail(FTC_CommandTicket& Ticket);
	void CancelTicket(FTC_CommandTicket& Ticket);
	void FlushPendingQueue();

	static int32 MaxRetriesForPriority(ETC_TicketPriority Priority);

private:
	UPROPERTY()
	TMap<FGuid, FTC_CommandTicket> ActiveTickets;

	// Tickets with no NPC assigned yet — retried on tick
	TArray<FGuid> PendingQueue;

	// NEW: interval in seconds between retry attempts per pending ticket
	UPROPERTY(EditAnywhere, Category = "Command System")
	float RetryInterval = 3.f;



	// NEW: flag set during DismissAllOccupants to suppress bonfire registration
	bool bSuppressBonfireOnIdle = false;

	// Tick rate — alter existing accumulator constant:
	float PendingFlushInterval = 0.5f; // twice per second
	float PendingFlushAccumulator = 0.f;
};
