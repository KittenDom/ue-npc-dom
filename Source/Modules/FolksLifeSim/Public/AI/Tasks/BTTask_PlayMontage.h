// Copyright @subajat1 2026.

#pragma once

#include "BehaviorTree/BTTaskNode.h"

#include "BTTask_PlayMontage.generated.h"

USTRUCT()
struct FBTPlayMontageMemory
{
	GENERATED_BODY()

public:
	TWeakObjectPtr<UAnimInstance> AnimInstance;
	TWeakObjectPtr<UAnimMontage> ActiveMontage;
	TWeakObjectPtr<UBehaviorTreeComponent> OwnerComp;
	bool bTaskFinished = false;
};

UCLASS()
class FOLKSLIFESIM_API UBTTask_PlayMontage : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_PlayMontage();

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;
	virtual FString GetStaticDescription() const override;
	virtual uint16 GetInstanceMemorySize() const override { return sizeof(FBTPlayMontageMemory); }

private:
	void HandleMontageEnded(UAnimMontage* Montage, bool bInterrupted, TWeakObjectPtr<UBehaviorTreeComponent> weakOwner, uint8* nodeMemory) const;

private:
	// The montage to play — assign in BT editor
	UPROPERTY(EditAnywhere, Category="Montage")
	TObjectPtr<UAnimMontage> MontageToPlay;

	// Play rate multiplier
	UPROPERTY(EditAnywhere, Category="Montage", meta=(ClampMin="0.1"))
	float PlayRate = 1.0f;

	// Which section to start from — leave None to start from the beginning
	UPROPERTY(EditAnywhere, Category="Montage")
	FName StartSection = NAME_None;

	/**
	 * If TRUE, the task succeeds when montage blends out (earlier than Ended)
	 * If FALSE, the task waits for OnMontageEnded (fully finished or interrupted)
	 */
	UPROPERTY(EditAnywhere, Category="Montage")
	bool bFinishOnBlendOut = false;

	// If true, returns Failed when montage is interrupted; Succeeded otherwise
	UPROPERTY(EditAnywhere, Category="Montage")
	bool bFailOnInterrupt = true;
};
