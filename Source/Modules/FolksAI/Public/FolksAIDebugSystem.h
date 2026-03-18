// Copyright @subajat1 2026.

#pragma once

#include "Subsystems/GameInstanceSubsystem.h"

#include "FolksAIDebugSystem.generated.h"

/**
 * 
 */
UCLASS()
class FOLKSAI_API UFolksAIDebugSystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;

public:
	UFUNCTION(BlueprintCallable, Category="AI Debug", meta=(ReturnDisplayName="Result"))
	FString GetPulseAIDebugSystem();

	UFUNCTION(BlueprintCallable, Category="AI Debug", meta=(ReturnDisplayName="Result"))
	FString GetAllActiveBlackboardData(struct FFolksAIDebugFilter params);

	UFUNCTION(BlueprintCallable, Category="AI Debug")
	FString SetBlackboardValue(struct FFolksAIBlackboardSetter params);

public:
	static bool ResolveKeyValue(
		const class UBlackboardComponent* bbCmp,
		const struct FBlackboardEntry& bbEntry,
		const struct FFolksAIDebugFilter& filter,
		FString& outTypeStr,
		FString& outValueStr,
		FString& outGroupStr);

private:
	static UFolksAIDebugSystem* liveInstance;
};
