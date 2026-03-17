// CombatComponent.cpp
// Implementation of the combat component with combo attacks and sphere trace hit detection

#include "CombatComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/DamageEvents.h"

UCombatComponent::UCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = Cast<ACharacter>(GetOwner());
}

void UCombatComponent::StartAttack()
{
	if (!bCanAttack || !OwnerCharacter)
	{
		return;
	}

	if (!AttackMontages.IsValidIndex(ComboCount))
	{
		return;
	}

	bCanAttack = false;

	UAnimInstance* AnimInstance = OwnerCharacter->GetMesh()->GetAnimInstance();
	if (AnimInstance && AttackMontages[ComboCount])
	{
		AnimInstance->Montage_Play(AttackMontages[ComboCount]);
	}

	PerformTrace();
}

void UCombatComponent::PerformTrace()
{
	if (!OwnerCharacter)
	{
		return;
	}

	FVector Start = OwnerCharacter->GetActorLocation();
	FVector End = Start + OwnerCharacter->GetActorForwardVector() * AttackRange;

	FHitResult HitResult;
	FCollisionShape SphereShape = FCollisionShape::MakeSphere(AttackRadius);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(OwnerCharacter);

	bool bHit = GetWorld()->SweepSingleByChannel(
		HitResult,
		Start,
		End,
		FQuat::Identity,
		ECC_Pawn,
		SphereShape,
		QueryParams
	);

	if (bHit && HitResult.GetActor())
	{
		UGameplayStatics::ApplyDamage(
			HitResult.GetActor(),
			BaseDamage,
			OwnerCharacter->GetInstigatorController(),
			OwnerCharacter,
			UDamageType::StaticClass()
		);

		OnHitDetected.Broadcast(HitResult.GetActor(), HitResult);
	}
}

void UCombatComponent::HandleComboWindow()
{
	if (ComboCount < MaxCombo - 1)
	{
		ComboCount++;
		bCanAttack = true;
	}
}

void UCombatComponent::ResetCombo()
{
	ComboCount = 0;
	bCanAttack = true;
}
