// Copyright @subajat1 2026.

#pragma once
#include "Enums/TC_JobType.h"
#include "Enums/TC_TicketPriority.h"
#include "Enums/TC_TicketState.h"

#include "TC_CommandTicket.generated.h"

USTRUCT(BlueprintType)
struct COMMANDER_API FTC_CommandTicket
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly)
	FGuid TicketID;

	UPROPERTY(BlueprintReadOnly)
	ETC_TicketState State = ETC_TicketState::Pending;

	UPROPERTY(BlueprintReadOnly)
	ETC_TicketPriority Priority = ETC_TicketPriority::SlightlyImportant;

	UPROPERTY(BlueprintReadOnly)
	ETC_JobType JobType = ETC_JobType::None;

	UPROPERTY(BlueprintReadOnly)
	int32 RetryCount = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 MaxRetries = 2; // set from Priority at creation

	UPROPERTY(BlueprintReadOnly)
	TWeakObjectPtr<AActor> Issuer; // Building

	UPROPERTY(BlueprintReadOnly)
	TWeakObjectPtr<AActor> Receiver; // NPC (null when Pending)

	UPROPERTY(BlueprintReadOnly)
	double NextRetryTime = 0.0;

	bool IsValid() const { return TicketID.IsValid() && State != ETC_TicketState::Cancelled; }
	bool IsPending() const { return State == ETC_TicketState::Pending; }
	bool CanRetry() const { return RetryCount < MaxRetries; }
};
