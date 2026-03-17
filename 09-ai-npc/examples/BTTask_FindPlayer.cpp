// BTTask_FindPlayer.cpp
// Retrieves the player pawn from the world and writes it to the blackboard

#include "BTTask_FindPlayer.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"
#include "AIController.h"

UBTTask_FindPlayer::UBTTask_FindPlayer()
{
	NodeName = TEXT("Find Player");
}

EBTNodeResult::Type UBTTask_FindPlayer::ExecuteTask(
	UBehaviorTreeComponent& OwnerComp,
	uint8* NodeMemory)
{
	UBlackboardComponent* BBComp = OwnerComp.GetBlackboardComponent();
	if (!BBComp)
	{
		return EBTNodeResult::Failed;
	}

	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController)
	{
		return EBTNodeResult::Failed;
	}

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (!PlayerPawn)
	{
		return EBTNodeResult::Failed;
	}

	BBComp->SetValueAsObject(TargetKey.SelectedKeyName, PlayerPawn);
	return EBTNodeResult::Succeeded;
}

FString UBTTask_FindPlayer::GetStaticDescription() const
{
	return TEXT("Find Player");
}
