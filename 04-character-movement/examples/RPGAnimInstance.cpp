// RPGAnimInstance.cpp
// Reads velocity, falling state, and acceleration from the owning character each frame.

#include "RPGAnimInstance.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

void URPGAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	APawn* Pawn = TryGetPawnOwner();
	if (Pawn)
	{
		CachedCharacter = Cast<ACharacter>(Pawn);
	}
}

void URPGAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (DeltaSeconds == 0.f || CachedCharacter == nullptr)
	{
		return;
	}

	// Scalar ground speed from the 3D velocity vector
	Speed = CachedCharacter->GetVelocity().Size();

	// True during jump ascent and fall descent
	UCharacterMovementComponent* Movement = CachedCharacter->GetCharacterMovement();
	bIsInAir = Movement->IsFalling();

	// True when the player is pressing a movement key
	bIsAccelerating = Movement->GetCurrentAcceleration().Size() > 0.f;
}
