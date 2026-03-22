// Copyright @subajat1 2026.


#include "Components//TC_CommandTicketComponent.h"

void UTC_CommandTicketComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UTC_CommandTicketComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

void UTC_CommandTicketComponent::ReceiveTicket(const FTC_CommandTicket& Ticket)
{
}

void UTC_CommandTicketComponent::AbandonTicket()
{
}

void UTC_CommandTicketComponent::NotifyArrival()
{
}
