// Copyright @subajat1 2026.


#include "Components/TC_BuildingCommandComponent.h"


UTC_BuildingCommandComponent::UTC_BuildingCommandComponent()
{

}

void UTC_BuildingCommandComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UTC_BuildingCommandComponent::EndPlay(const EEndPlayReason::Type reason)
{
	Super::EndPlay(reason);
}

void UTC_BuildingCommandComponent::RequestWorkers()
{
}

void UTC_BuildingCommandComponent::OnWorkerArrived(AActor* Worker, const FGuid& TicketID)
{
}

void UTC_BuildingCommandComponent::OnWorkerRequestFailed(const FGuid& TicketID)
{
}

void UTC_BuildingCommandComponent::OnOptOut()
{
}

void UTC_BuildingCommandComponent::ResetRetryBudget()
{
}

bool UTC_BuildingCommandComponent::ConsumeRetry()
{
	return false;
}

void UTC_BuildingCommandComponent::RemoveTicket(const FGuid& TicketID)
{
}

