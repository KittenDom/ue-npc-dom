// Copyright @subajat1 2026.


#include "Controllers/FolkController.h"

#include "FolksSettings.h"
#include "FolksUtil.h"
#include "Components/FolkBehavior.h"
#include "Components/FolkMover.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISenseConfig_Sight.h"


AFolkController::AFolkController()
{
	PrimaryActorTick.bCanEverTick = false;

	PerceptionComponentInitialSetup();

	moverComponent = CreateDefaultSubobject<UFolkMover>("FolkMoverComponent");
}

void AFolkController::BeginPlay()
{
	Super::BeginPlay();

	AAIController::ClearFocus(EAIFocusPriority::Default);
	AAIController::ClearFocus(EAIFocusPriority::Gameplay);
	AAIController::ClearFocus(EAIFocusPriority::Move);
}

void AFolkController::EndPlay(const EEndPlayReason::Type endPlayReason)
{
	if (UAIPerceptionComponent* perceptionComp = GetPerceptionComponent())
	{
		perceptionComp->OnPerceptionUpdated.RemoveAll(this);
	}

	Super::EndPlay(endPlayReason);
}

void AFolkController::OnPossess(APawn* inPawn)
{
	Super::OnPossess(inPawn);

	UAIPerceptionComponent* perceptionComp = GetPerceptionComponent();
	if (!perceptionComp)
	{
		return;
	}

	perceptionComp->Deactivate();

	if (!GetWorld())
	{
		return;
	}

	GetWorld()->GetTimerManager().SetTimer(
		onPossessTimerHandle,
		FTimerDelegate::CreateUObject(this, &ThisClass::OnPossessedReinitialization),
		GetDefault<UFolksSettings>()->OnPossessedPawnDelayTime,
		false);

	// if (GetDefault<UFolksSettings>()->bIsRoutineCheckEnabled)
	// {
	GetWorld()->GetTimerManager().SetTimer(
		onCheckTimerHandle,
		FTimerDelegate::CreateUObject(this, &AFolkController::OnRoutineCheck),
		GetDefault<UFolksSettings>()->OnCheckTime,
		true);
	//}
}

void AFolkController::SetupBehaviorComponent()
{
	if (behaviorComponent)
	{
		return;
	}

	behaviorComponent = NewObject<UFolkBehavior>(this, "BehaviorComp");
	if (behaviorComponent)
	{
		behaviorComponent->RegisterComponent();
		
		moverComponent->MoveToIdleLocation(500.f);

		GetWorld()->GetTimerManager().SetTimer(
			onStartWorkTimerHandle,
			FTimerDelegate::CreateUObject(this, &ThisClass::OnStartWorking),
			5.f,
			false);
	}
}

void AFolkController::PerceptionComponentInitialSetup()
{
	UAIPerceptionComponent* folkPerception = CreateDefaultSubobject<UAIPerceptionComponent>("FolkPerception");
	if (!folkPerception)
	{
		return;
	}

	UAISenseConfig_Sight* sightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>("FolkSightConfig");
	sightConfig->SightRadius = 100.f;
	sightConfig->LoseSightRadius = 200.f;
	sightConfig->PeripheralVisionAngleDegrees = 90.f;
	sightConfig->DetectionByAffiliation.bDetectEnemies = true;
	sightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	sightConfig->DetectionByAffiliation.bDetectFriendlies = true;
	sightConfig->SetMaxAge(5.f);

	UAISenseConfig_Hearing* hearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>("FolkHearingConfig");
	hearingConfig->HearingRange = 200.f;
	hearingConfig->DetectionByAffiliation.bDetectEnemies = true;
	hearingConfig->DetectionByAffiliation.bDetectNeutrals = true;
	hearingConfig->DetectionByAffiliation.bDetectFriendlies = true;
	hearingConfig->SetMaxAge(5.f);

	folkPerception->ConfigureSense(*sightConfig);
	folkPerception->SetDominantSense(sightConfig->GetSenseImplementation());
	folkPerception->ConfigureSense(*hearingConfig);
	folkPerception->OnPerceptionUpdated.AddDynamic(this, &ThisClass::OnPerceptionUpdated);
	// folkPerception->Deactivate();

	SetPerceptionComponent(*folkPerception);
}

void AFolkController::OnPossessedReinitialization()
{
	UE_LOG(LogTemp, Warning, TEXT("%hs"), __FUNCTION__);

	bRoutineCheckEnabled = true;

	if (!GetWorld())
	{
		return;
	}
	GetWorld()->GetTimerManager().ClearTimer(onPossessTimerHandle);
}

void AFolkController::OnRoutineCheck()
{
	if (!bRoutineCheckEnabled)
	{
		return;
	}
}

void AFolkController::OnStartWorking()
{
	UpdateSightConfig(2000.f, 2500.f, 200.f);

	onStartWorkTimerHandle.Invalidate();
}

void AFolkController::UpdateSightConfig(const float sightRadius, const float loseSightRadius, const float peripheralVisionAngleDegrees)
{
	UAIPerceptionComponent* perceptionComp = GetPerceptionComponent();
	if (!perceptionComp)
	{
		return;
	}

	UAISenseConfig_Sight* sightConfig = Cast<UAISenseConfig_Sight>(perceptionComp->GetSenseConfig(UAISense::GetSenseID<UAISense_Sight>()));
	if (!sightConfig)
	{
		return;
	}

	sightConfig->SightRadius = sightRadius;
	sightConfig->LoseSightRadius = loseSightRadius;
	sightConfig->PeripheralVisionAngleDegrees = peripheralVisionAngleDegrees;

	perceptionComp->ConfigureSense(*sightConfig);
	perceptionComp->RequestStimuliListenerUpdate();
}

void AFolkController::UpdateHearingConfig(const float hearingRange)
{
	UAIPerceptionComponent* perceptionComp = GetPerceptionComponent();
	if (!perceptionComp)
	{
		return;
	}

	UAISenseConfig_Hearing* hearingConfig = Cast<UAISenseConfig_Hearing>(
		perceptionComp->GetSenseConfig(UAISense::GetSenseID<UAISense_Hearing>())
		);
	if (!hearingConfig)
	{
		return;
	}

	hearingConfig->HearingRange = hearingRange;

	perceptionComp->ConfigureSense(*hearingConfig);
	perceptionComp->RequestStimuliListenerUpdate();
}

void AFolkController::SetPerceptionEnabled(const TSubclassOf<UAISense> senseClass, const bool bEnabled)
{
	UAIPerceptionComponent* perceptionComp = GetPerceptionComponent();
	if (!perceptionComp || !senseClass)
	{
		return;
	}

	if (bEnabled)
	{
		if (!perceptionComp->IsActive())
		{
			perceptionComp->Activate();
		}

		perceptionComp->SetSenseEnabled(senseClass, true);
	}
	else
	{
		perceptionComp->SetSenseEnabled(senseClass, false);
	}
}

void AFolkController::OnPerceptionUpdated(const TArray<AActor*>& updatedPerceivedActors)
{
	// Perception update callback - implement perception response logic here

	if (hunt)
	{
		return;
	}

	for (AActor* actor : updatedPerceivedActors)
	{
		if (actor->HasAnyFlags(RF_BeginDestroyed))
		{
			continue;
		}

		if (actor->Tags.Contains(FName("huntable")))
		{
			hunt = actor;
			
			if (behaviorComponent)
			{
				behaviorComponent->Hunting(hunt);
			}
			break;
		}
	}
}
