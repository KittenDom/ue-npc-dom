// Copyright @subajat1 2026.

#pragma once

#include "UObject/Interface.h"

#include "GI_InteractiveInterface.generated.h"

UINTERFACE(MinimalAPI)
class UGI_InteractiveInterface : public UInterface
{
	GENERATED_BODY()
};

class GENERICINTERACTIVITY_API IGI_InteractiveInterface
{
	GENERATED_BODY()

public:
	virtual void ProceedInteractiveRequest() = 0;

};
