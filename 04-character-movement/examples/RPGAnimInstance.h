// RPGAnimInstance.h
// Custom UAnimInstance subclass that exposes movement data to the Animation Blueprint.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "RPGAnimInstance.generated.h"

class ACharacter;

UCLASS()
class YOURPROJECT_API URPGAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	// Called once when the anim instance is initialized
	virtual void NativeInitializeAnimation() override;

	// Called every frame to update animation parameters
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

	// Ground speed of the character (used by Blend Space)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float Speed = 0.f;

	// True when the character is airborne (jumping or falling)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	bool bIsInAir = false;

	// True when the player is providing movement input
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	bool bIsAccelerating = false;

private:
	UPROPERTY()
	ACharacter* CachedCharacter = nullptr;
};
