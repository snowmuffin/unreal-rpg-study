# 05. UE5 Enhanced Input System

## Learning Objectives

1. Understand the differences between Legacy Input and Enhanced Input, and explain why Enhanced Input should be chosen
2. Understand the roles of `UInputAction` and `UInputMappingContext` and how they relate to each other
3. Create and configure Input Action and Input Mapping Context assets in the editor
4. Bind Enhanced Input in C++ and write handler functions
5. Distinguish and utilize each stage of `ETriggerEvent` (Started, Triggered, Completed, Ongoing)

---

## Key Concepts

### 1. Why Use Enhanced Input

| Legacy Input | Enhanced Input |
|-------------|---------------|
| `BindAxis` / `BindAction` | Asset-based `UInputAction` |
| Key mappings hardcoded in C++ / Project Settings | Dynamically changeable at runtime via `UInputMappingContext` |
| Single float (Axis) or bool (Action) | `FInputActionValue` — supports bool, float, Vector2D, Vector3D |
| Difficult to handle simultaneous input priority | Fine-grained control with Trigger and Modifier systems |
| Cumbersome to support gamepad and keyboard simultaneously | Multiple key mappings per single Action |

> **Legacy Input is deprecated in UE5.** Always use Enhanced Input for new projects.

### 2. Core Components

```
UInputAction (IA)          — "What to do" (Move, Jump, Attack, etc.)
UInputMappingContext (IMC) — "Which key maps to which Action"
Trigger                    — Under what conditions the input fires
Modifier                   — Transforms the input value (Negate, Swizzle, DeadZone, etc.)
```

### 3. Input Action Asset Design (Created in Editor)

Basic actions needed for an RPG project:

| Action Name | Value Type | Purpose |
|-------------|-----------|---------|
| `IA_Move` | `Axis2D (Vector2D)` | WASD movement |
| `IA_Look` | `Axis2D (Vector2D)` | Mouse look |
| `IA_Jump` | `Digital (Bool)` | Jump |
| `IA_Attack` | `Digital (Bool)` | Basic attack |
| `IA_Interact` | `Digital (Bool)` | NPC dialogue, item pickup |

### 4. Input Mapping Context Configuration

Bind keys to actions in the **IMC_Default** asset:

```
IA_Move:
  W → Modifier: Swizzle(YXZ)             // (0,1) → Forward
  S → Modifier: Swizzle(YXZ), Negate     // (0,-1) → Backward
  A → Modifier: Negate                    // (-1,0) → Left
  D → (default)                           // (1,0) → Right

IA_Look:
  Mouse XY → (default)

IA_Jump:
  Space Bar → Trigger: Pressed

IA_Attack:
  Left Mouse Button → Trigger: Pressed

IA_Interact:
  E → Trigger: Pressed
```

**Modifier Descriptions:**
- `Negate`: Inverts the value (multiplies by -1)
- `Swizzle(YXZ)`: Swaps axes (maps a 1D input to the Y-axis of a 2D value)
- `DeadZone`: Ignores minor gamepad stick movements

### 5. ETriggerEvent Types

```
Started    — The moment input first begins (first frame of key down)
Triggered  — Fires continuously while the condition is met (every frame while held)
Completed  — The moment input ends (key up)
Ongoing    — Input is active but the trigger condition is not yet satisfied
```

Usage examples in an RPG:
- **Movement**: `ETriggerEvent::Triggered` (move continuously while key is held)
- **Jump**: `ETriggerEvent::Started` (fire once the moment the key is pressed)
- **Charged Attack**: `Started` (begin charging) → `Ongoing` (charge gauge increases) → `Completed` (release)

### 6. Registering the Mapping Context (C++)

Register via the subsystem in the PlayerController's `BeginPlay`:

```cpp
if (APlayerController* PC = Cast<APlayerController>(GetController()))
{
    UEnhancedInputLocalPlayerSubsystem* Subsystem =
        ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());

    if (Subsystem)
    {
        // Priority 0 = default mapping; higher numbers take precedence
        Subsystem->AddMappingContext(DefaultMappingContext, 0);
    }
}
```

> **Why do this in the PlayerController?** Because the Mapping Context is bound to the local player, and accessing the subsystem requires `ULocalPlayer`.

---

## Practice Guide

### Step 1: Create Input Action Assets
1. Content Browser → Right-click → **Input → Input Action**
2. Create `IA_Move`, `IA_Look`, `IA_Jump`, `IA_Attack`, `IA_Interact`
3. Set the **Value Type** for each action (see table above)

### Step 2: Create an Input Mapping Context Asset
1. Content Browser → Right-click → **Input → Input Mapping Context**
2. Create `IMC_Default`
3. Add keys to each Action and configure Modifiers (see section above)

### Step 3: Write a C++ PlayerController
1. Create `ARPGPlayerController` inheriting from `APlayerController`
2. Example code: `examples/RPGPlayerController.h`, `examples/RPGPlayerController.cpp`
3. Register the Mapping Context in `BeginPlay`
4. Bind Actions in `SetupInputComponent`

### Step 4: Verify Project Settings
1. **Edit → Project Settings → Input**
2. Confirm that **Default Input Component Class** is set to `EnhancedInputComponent`
3. Confirm that **Default Player Input Class** is set to `EnhancedPlayerInput`

### Step 5: Test
1. Set `RPGPlayerController` as the Player Controller Class in the Game Mode
2. In PIE (Play In Editor), verify WASD movement, mouse look, and Space jump

---

## C++ Code Walkthrough

### RPGPlayerController.h / .cpp (see `examples/`)

**Header Layout:**
```cpp
UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
UInputMappingContext* DefaultMappingContext;

UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
UInputAction* MoveAction;
```
- `UPROPERTY(EditAnywhere)` allows linking assets in the editor
- `EditAnywhere` is used so derived Blueprint classes can also assign them

**BeginPlay — Registering the Mapping Context:**
```cpp
UEnhancedInputLocalPlayerSubsystem* Subsystem =
    ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(
        GetLocalPlayer()
    );
Subsystem->AddMappingContext(DefaultMappingContext, 0);
```
- `GetLocalPlayer()` is a member function of `APlayerController`
- Priority `0` is the default priority. When switching to a UI mode, add a higher-priority IMC to override existing input

**SetupInputComponent — Binding Actions:**
```cpp
UEnhancedInputComponent* EnhancedInput =
    CastChecked<UEnhancedInputComponent>(InputComponent);

EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ARPGPlayerController::Move);
```
- `CastChecked`: Crashes on cast failure → immediately reveals that Enhanced Input is not configured in Project Settings
- `BindAction` with `ETriggerEvent` specified → the handler is only called during that event stage

**Move Handler:**
```cpp
void ARPGPlayerController::Move(const FInputActionValue& Value)
{
    FVector2D MoveVector = Value.Get<FVector2D>();
    // MoveVector.Y = forward/backward (W/S), MoveVector.X = left/right (A/D)
}
```
- Extract the appropriate type from `FInputActionValue` using `Get<T>()`
- Since `IA_Move` has a Value Type of `Axis2D`, retrieve it as `FVector2D`

**Look Handler:**
```cpp
AddControllerYawInput(LookVector.X);
AddControllerPitchInput(LookVector.Y);
```
- Yaw = horizontal rotation, Pitch = vertical rotation
- If the Spring Arm has `bUsePawnControlRotation = true`, these values are directly reflected in the camera

---

## Checklist

- [ ] Can you name at least 3 differences between Legacy Input and Enhanced Input?
- [ ] Can you distinguish the roles of `UInputAction` and `UInputMappingContext`?
- [ ] Can you correctly set the Value Type for an Input Action in the editor?
- [ ] Do you understand the roles of Modifiers (Negate, Swizzle) and can you apply them to WASD mappings?
- [ ] Can you explain the differences between Started / Triggered / Completed in `ETriggerEvent`?
- [ ] Can you register a Mapping Context via `UEnhancedInputLocalPlayerSubsystem` in C++?
- [ ] Do you know why `CastChecked<UEnhancedInputComponent>` is used?
- [ ] Can you extract a movement vector using `FInputActionValue::Get<FVector2D>()`?
- [ ] Can you move a character using `AddMovementInput` in a Move handler?
- [ ] Do you understand the concept of switching input modes using multiple Mapping Contexts with different Priorities?
