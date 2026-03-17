// RPGPlayerController.cpp
// Registers the default mapping context and binds Enhanced Input actions to handler functions.

#include "RPGPlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "GameFramework/Character.h"

void ARPGPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Register the default input mapping context with the Enhanced Input subsystem
	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());

	if (Subsystem && DefaultMappingContext)
	{
		Subsystem->AddMappingContext(DefaultMappingContext, 0);
	}
}

void ARPGPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInput =
		CastChecked<UEnhancedInputComponent>(InputComponent);

	// Movement — fires every frame while keys are held
	if (MoveAction)
	{
		EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ARPGPlayerController::Move);
	}

	// Camera look — fires every frame while mouse moves
	if (LookAction)
	{
		EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &ARPGPlayerController::Look);
	}

	// Jump — Started for press, Completed for release
	if (JumpAction)
	{
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Started, this, &ARPGPlayerController::StartJump);
		EnhancedInput->BindAction(JumpAction, ETriggerEvent::Completed, this, &ARPGPlayerController::StopJump);
	}

	// Interact — single press
	if (InteractAction)
	{
		EnhancedInput->BindAction(InteractAction, ETriggerEvent::Started, this, &ARPGPlayerController::Interact);
	}

	// Attack — single press
	if (AttackAction)
	{
		EnhancedInput->BindAction(AttackAction, ETriggerEvent::Started, this, &ARPGPlayerController::Attack);
	}
}

void ARPGPlayerController::Move(const FInputActionValue& Value)
{
	FVector2D MoveVector = Value.Get<FVector2D>();

	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn == nullptr)
	{
		return;
	}

	// Derive forward/right directions from the controller's yaw rotation
	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);

	const FVector ForwardDir = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDir = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	ControlledPawn->AddMovementInput(ForwardDir, MoveVector.Y);
	ControlledPawn->AddMovementInput(RightDir, MoveVector.X);
}

void ARPGPlayerController::Look(const FInputActionValue& Value)
{
	FVector2D LookVector = Value.Get<FVector2D>();

	AddYawInput(LookVector.X);
	AddPitchInput(LookVector.Y);
}

void ARPGPlayerController::StartJump()
{
	ACharacter* ControlledCharacter = Cast<ACharacter>(GetPawn());
	if (ControlledCharacter)
	{
		ControlledCharacter->Jump();
	}
}

void ARPGPlayerController::StopJump()
{
	ACharacter* ControlledCharacter = Cast<ACharacter>(GetPawn());
	if (ControlledCharacter)
	{
		ControlledCharacter->StopJumping();
	}
}

void ARPGPlayerController::Interact()
{
	// Interaction logic goes here (e.g., line trace for interactable actors)
}

void ARPGPlayerController::Attack()
{
	// Attack logic goes here (e.g., trigger attack montage, combo system)
}
