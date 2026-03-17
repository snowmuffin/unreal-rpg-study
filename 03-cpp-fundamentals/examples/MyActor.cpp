#include "MyActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"

AMyActor::AMyActor()
{
	PrimaryActorTick.bCanEverTick = true;

	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
	RootComponent = MeshComp;

	LightComp = CreateDefaultSubobject<UPointLightComponent>(TEXT("LightComp"));
	LightComp->SetupAttachment(RootComponent);
	LightComp->SetIntensity(3000.0f);
}

void AMyActor::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Display, TEXT("AMyActor::BeginPlay — %s spawned with %.1f HP"), *GetName(), Health);
}

void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AMyActor::ApplyDamage(float Amount)
{
	if (Amount <= 0.0f)
	{
		return;
	}

	Health -= Amount;
	UE_LOG(LogTemp, Warning, TEXT("%s took %.1f damage — remaining HP: %.1f"), *GetName(), Amount, Health);

	if (Health <= 0.0f)
	{
		Health = 0.0f;
		UE_LOG(LogTemp, Error, TEXT("%s is dead. Destroying actor."), *GetName());
		Destroy();
	}
}
