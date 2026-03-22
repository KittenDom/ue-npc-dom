// Copyright @subajat1 2026.


#include "TC_CommandSystem.h"

void UTC_CommandSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
}

void UTC_CommandSystem::Deinitialize()
{
	Super::Deinitialize();
}

void UTC_CommandSystem::Tick(float DeltaTime)
{
}

TStatId UTC_CommandSystem::GetStatId() const
{
	return TStatId();
}

FGuid UTC_CommandSystem::RequestWorker(AActor* Issuer, ETC_JobType JobType, ETC_TicketPriority Priority, float SearchRadius)
{
	return FGuid();
}

void UTC_CommandSystem::OnIssuerDestroyed(AActor* Issuer)
{
}

void UTC_CommandSystem::OnReceiverLost(const FGuid& TicketID)
{
}

bool UTC_CommandSystem::ValidateAndFulfillTicket(const FGuid& TicketID, AActor* ArrivingNPC)
{
	return false;
}

bool UTC_CommandSystem::GetTicket(const FGuid& TicketID, FTC_CommandTicket& OutTicket) const
{
	return false;
}

void UTC_CommandSystem::DismissAllOccupants()
{
}

TArray<AActor*> UTC_CommandSystem::FindIdleNPCsNearby(AActor* Issuer, float Radius) const
{
	return TArray<AActor*>();
}

void UTC_CommandSystem::AssignTicketToNPC(FTC_CommandTicket& Ticket, AActor* NPC)
{
}

void UTC_CommandSystem::TryAssignOrQueue(FTC_CommandTicket& Ticket, float SearchRadius)
{
}

void UTC_CommandSystem::RetryOrFail(FTC_CommandTicket& Ticket)
{
}

void UTC_CommandSystem::CancelTicket(FTC_CommandTicket& Ticket)
{
}

void UTC_CommandSystem::FlushPendingQueue()
{
}

int32 UTC_CommandSystem::MaxRetriesForPriority(ETC_TicketPriority Priority)
{
	return -1;
}
