// RPGAIController.cpp
// Implementation: blackboard/BT initialization, sight perception setup, and target tracking

#include "RPGAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"

const FName ARPGAIController::TargetActorKey = TEXT("TargetActor");
const FName ARPGAIController::PatrolLocationKey = TEXT("PatrolLocation");
const FName ARPGAIController::StateKey = TEXT("State");

ARPGAIController::ARPGAIController()
{
	SetupPerceptionSystem();
}

void ARPGAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (BehaviorTreeAsset && BlackboardAsset)
	{
		UBlackboardComponent* BBComp = nullptr;
		UseBlackboard(BlackboardAsset, BBComp);
		RunBehaviorTree(BehaviorTreeAsset);
	}
}

void ARPGAIController::SetupPerceptionSystem()
{
	AIPerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerceptionComp"));
	SetPerceptionComponent(*AIPerceptionComp);

	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = 1500.0f;
	SightConfig->LoseSightRadius = 2000.0f;
	SightConfig->PeripheralVisionAngleDegrees = 60.0f;
	SightConfig->SetMaxAge(5.0f);

	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = false;

	AIPerceptionComp->ConfigureSense(*SightConfig);
	AIPerceptionComp->SetDominantSense(UAISense_Sight::StaticClass());

	AIPerceptionComp->OnTargetPerceptionUpdated.AddDynamic(
		this, &ARPGAIController::OnTargetPerceptionUpdated
	);
}

void ARPGAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	UBlackboardComponent* BBComp = GetBlackboardComponent();
	if (!BBComp)
	{
		return;
	}

	if (Stimulus.WasSuccessfullySensed())
	{
		BBComp->SetValueAsObject(TargetActorKey, Actor);
	}
	else
	{
		BBComp->ClearValue(TargetActorKey);
	}
}
