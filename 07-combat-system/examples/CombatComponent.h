// CombatComponent.h
// Combat component handling melee attacks with combo system and hit detection

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHitDetected, AActor*, HitActor, const FHitResult&, HitResult);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class YOURPROJECT_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UCombatComponent();

	// --- Combat Properties ---

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float BaseDamage = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AttackRange = 200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AttackRadius = 50.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	bool bCanAttack = true;

	// --- Combo System ---

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Combo")
	TArray<UAnimMontage*> AttackMontages;

	UPROPERTY(BlueprintReadOnly, Category = "Combat|Combo")
	int32 ComboCount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Combo")
	int32 MaxCombo = 3;

	// --- Delegates ---

	UPROPERTY(BlueprintAssignable, Category = "Combat|Events")
	FOnHitDetected OnHitDetected;

	// --- Functions ---

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void StartAttack();

	UFUNCTION(BlueprintCallable, Category = "Combat|Combo")
	void HandleComboWindow();

	UFUNCTION(BlueprintCallable, Category = "Combat|Combo")
	void ResetCombo();

protected:
	virtual void BeginPlay() override;

	// Sphere trace for hit detection in front of the character
	UFUNCTION()
	void PerformTrace();

private:
	UPROPERTY()
	TObjectPtr<ACharacter> OwnerCharacter;
};
