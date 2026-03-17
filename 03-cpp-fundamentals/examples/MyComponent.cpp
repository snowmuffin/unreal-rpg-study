#include "MyComponent.h"

UMyComponent::UMyComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UMyComponent::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Display, TEXT("UMyComponent::BeginPlay — attached to %s, Speed=%.1f"),
	       *GetOwner()->GetName(), Speed);
}

void UMyComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                 FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bIsActive)
	{
		return;
	}

	AActor* Owner = GetOwner();
	if (Owner)
	{
		const FVector Forward = Owner->GetActorForwardVector();
		Owner->AddActorWorldOffset(Forward * Speed * DeltaTime, true);
	}
}

void UMyComponent::Activate()
{
	bIsActive = true;
	UE_LOG(LogTemp, Display, TEXT("UMyComponent activated on %s"), *GetOwner()->GetName());
}

void UMyComponent::Deactivate()
{
	bIsActive = false;
	UE_LOG(LogTemp, Display, TEXT("UMyComponent deactivated on %s"), *GetOwner()->GetName());
}
