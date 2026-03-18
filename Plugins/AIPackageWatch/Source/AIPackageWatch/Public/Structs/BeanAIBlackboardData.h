#pragma once

#include "BeanAIBlackboardData.generated.h"

struct FBeanBlackboardEntry;

USTRUCT(BlueprintType)
struct FBeanAIBlackboardData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="AI Debug")
	FString PawnName;

	UPROPERTY(BlueprintReadOnly, Category="AI Debug")
	TArray<FBeanBlackboardEntry> Entries;
};
