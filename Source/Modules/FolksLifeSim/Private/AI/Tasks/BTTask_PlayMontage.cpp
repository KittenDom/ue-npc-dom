// Copyright @subajat1 2026.


#include "AI/Tasks/BTTask_PlayMontage.h"

#include "AIController.h"
#include "GameFramework/Character.h"

UBTTask_PlayMontage::UBTTask_PlayMontage()
{
	NodeName = TEXT("Play Montage");
	bNotifyTaskFinished = true;
}

EBTNodeResult::Type UBTTask_PlayMontage::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	const AAIController* aic = OwnerComp.GetAIOwner();
	if (!aic)
	{
		return EBTNodeResult::Failed;
	}

	const ACharacter* Character = Cast<ACharacter>(aic->GetPawn());
	if (!Character)
	{
		return EBTNodeResult::Failed;
	}

	UAnimInstance* animInstance = Character->GetMesh() ? Character->GetMesh()->GetAnimInstance() : nullptr;
	if (!animInstance)
	{
		return EBTNodeResult::Failed;
	}

	if (!MontageToPlay)
	{
		return EBTNodeResult::Failed;
	}

	FBTPlayMontageMemory* memory = CastInstanceNodeMemory<FBTPlayMontageMemory>(NodeMemory);
	*memory = FBTPlayMontageMemory();
	memory->AnimInstance = animInstance;
	memory->ActiveMontage = MontageToPlay;
	memory->OwnerComp = &OwnerComp;
	memory->bTaskFinished = false;

	const float duration = animInstance->Montage_Play(MontageToPlay, PlayRate);
	if (duration <= 0.f)
	{
		UE_LOG(LogTemp, Warning, TEXT("BTTask_PlayMontage: Montage_Play returned 0 —> check montage asset and skeleton compatibility"));
		return EBTNodeResult::Failed;
	}

	if (StartSection != NAME_None)
	{
		animInstance->Montage_JumpToSection(StartSection, MontageToPlay);
	}

	FOnMontageEnded endDelegate;
	// endDelegate.BindUObject(this, &ThisClass::HandleMontageEnded, TWeakObjectPtr<UBehaviorTreeComponent>(&OwnerComp), NodeMemory);
	endDelegate.BindLambda([this, NodeMemory, WeakOwner = TWeakObjectPtr<UBehaviorTreeComponent>(&OwnerComp)](UAnimMontage* Montage, bool bInterrupted)
	{
		FBTPlayMontageMemory* memory = CastInstanceNodeMemory<FBTPlayMontageMemory>(NodeMemory);
		if (!memory || memory->bTaskFinished)
		{
			return;
		}

		memory->bTaskFinished = true; // Check owner validity AFTER marking finished -> so we never double-call regardless of path

		if (!WeakOwner.IsValid())
		{
			return; // owner gone — safe to abandon
		}

		FinishLatentTask(*WeakOwner.Get(), (bInterrupted && bFailOnInterrupt) ? EBTNodeResult::Failed : EBTNodeResult::Succeeded);
	});

	if (bFinishOnBlendOut)
	{
		animInstance->Montage_SetBlendingOutDelegate(endDelegate, MontageToPlay);
	}
	else
	{
		animInstance->Montage_SetEndDelegate(endDelegate, MontageToPlay);
	}

	return EBTNodeResult::InProgress;
}

void UBTTask_PlayMontage::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
	if (FBTPlayMontageMemory* memory = CastInstanceNodeMemory<FBTPlayMontageMemory>(NodeMemory))
	{
		memory->bTaskFinished = true;
		if (memory->AnimInstance.IsValid() && memory->ActiveMontage.IsValid())
		{
			UAnimInstance* animInstance = memory->AnimInstance.Get();
			if (animInstance->Montage_IsPlaying(memory->ActiveMontage.Get()))
			{
				animInstance->Montage_Stop(0.25f, memory->ActiveMontage.Get());
			}

			FOnMontageEnded emptyDelegate;
			animInstance->Montage_SetBlendingOutDelegate(emptyDelegate, memory->ActiveMontage.Get());
			animInstance->Montage_SetEndDelegate(emptyDelegate, memory->ActiveMontage.Get());
		}
	}
}

FString UBTTask_PlayMontage::GetStaticDescription() const
{
	return FString::Printf(
		TEXT("Montage: %s\nRate: %.2f  BlendOut: %s  FailOnInterrupt: %s"),
		MontageToPlay ? *MontageToPlay->GetName() : TEXT("None"),
		PlayRate,
		bFinishOnBlendOut ? TEXT("yes") : TEXT("no"),
		bFailOnInterrupt ? TEXT("yes") : TEXT("no"));
}

void UBTTask_PlayMontage::HandleMontageEnded(UAnimMontage* Montage, bool bInterrupted, TWeakObjectPtr<UBehaviorTreeComponent> weakOwner, uint8* nodeMemory) const
{
	if (!weakOwner.IsValid())
	{
		return;
	}

	FBTPlayMontageMemory* memory = reinterpret_cast<FBTPlayMontageMemory*>(nodeMemory);
	if (!memory || memory->bTaskFinished)
	{
		return;
	}

	memory->bTaskFinished = true;
	FinishLatentTask(*weakOwner.Get(), (bInterrupted && bFailOnInterrupt) ? EBTNodeResult::Failed : EBTNodeResult::Succeeded);
}
