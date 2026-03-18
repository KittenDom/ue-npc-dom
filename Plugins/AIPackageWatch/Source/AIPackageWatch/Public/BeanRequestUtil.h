// Copyright @subajat1 2026.

#pragma once

#include "Interfaces/IHttpRequest.h"
#include "Kismet/BlueprintFunctionLibrary.h"

#include "BeanRequestUtil.generated.h"

/**
 * 
 */
UCLASS()
class UBeanRequestUtil : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	static UWorld* GetCurrentWorld(const bool bAllowedPIE);
	static void ComposeRequestRemoteObjectCall(const FString& objectPath, const FString& functionName, const FHttpRequestCompleteDelegate& onCompletedRequestCallback = nullptr);
};
