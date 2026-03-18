#pragma once

#include "BeanBlackboardEntry.generated.h"

USTRUCT(BlueprintType)
struct FBeanBlackboardEntry
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="AI Debug")
	FString Key;

	UPROPERTY(BlueprintReadOnly, Category="AI Debug")
	FString Value;
};
