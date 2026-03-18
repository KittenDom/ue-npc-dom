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

	ACharacter* Character = Cast<ACharacter>(aic->GetPawn());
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

	// Initialize node memory for this instance
	FBTPlayMontageMemory* memory = CastInstanceNodeMemory<FBTPlayMontageMemory>(NodeMemory);
	*memory = FBTPlayMontageMemory();
	memory->OwnerComp = &OwnerComp;
	memory->bTaskFinished = false;

	// Play the montage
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
	endDelegate.BindUObject(this, &UBTTask_PlayMontage::HandleMontageEnded, TWeakObjectPtr<UBehaviorTreeComponent>(&OwnerComp), NodeMemory);

	if (bFinishOnBlendOut)
	{
		// memory->OnMontageBlendOutHandle = animInstance->Montage_SetBlendingOutDelegate(EndDelegate, MontageToPlay);
		animInstance->Montage_SetBlendingOutDelegate(endDelegate, MontageToPlay);
		memory->OnMontageBlendOutHandle = endDelegate;
	}
	else
	{
		// memory->OnMontageEndedHandle = animInstance->Montage_SetEndDelegate(EndDelegate, MontageToPlay);
		animInstance->Montage_SetEndDelegate(endDelegate, MontageToPlay);
		memory->OnMontageEndedHandle = endDelegate;
	}

	return EBTNodeResult::InProgress;
}

void UBTTask_PlayMontage::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
	const AAIController* aic = OwnerComp.GetAIOwner();
	if (!aic)
	{
		return;
	}

	const ACharacter* character = Cast<ACharacter>(aic->GetPawn());
	if (!character)
	{
		return;
	}

	UAnimInstance* animInstance = character->GetMesh() ? character->GetMesh()->GetAnimInstance() : nullptr;
	if (!animInstance)
	{
		return;
	}

	if (FBTPlayMontageMemory* memory = CastInstanceNodeMemory<FBTPlayMontageMemory>(NodeMemory))
	{
		memory->bTaskFinished = true;
	}

	// Only stop if the montage is still playing — avoid stomping another montage
	if (MontageToPlay && animInstance->Montage_IsPlaying(MontageToPlay))
	{
		animInstance->Montage_Stop(0.25f, MontageToPlay);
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

void UBTTask_PlayMontage::HandleMontageEnded(UAnimMontage* Montage, bool bInterrupted, TWeakObjectPtr<UBehaviorTreeComponent> WeakOwner, uint8* NodeMemory)
{
	if (!WeakOwner.IsValid())
	{
		return;
	}

	FBTPlayMontageMemory* memory = reinterpret_cast<FBTPlayMontageMemory*>(NodeMemory);
	if (!memory || memory->bTaskFinished)
	{
		return;
	}

	memory->bTaskFinished = true;
	const EBTNodeResult::Type Result = (bInterrupted && bFailOnInterrupt) ? EBTNodeResult::Failed : EBTNodeResult::Succeeded;

	FinishLatentTask(*WeakOwner.Get(), Result);
}
