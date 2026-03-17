# 04. Character & Movement System

## Learning Objectives

1. Understand the difference between `ACharacter` and `APawn`, and choose the appropriate base class for an RPG character
2. Adjust the key properties of `UCharacterMovementComponent` to achieve the desired movement feel
3. Set up a third-person camera using the Spring Arm + Camera combination
4. Build movement animations using the Animation Blueprint's State Machine and Blend Space
5. Implement character movement, jumping, and sprinting in C++

---

## Key Concepts

### 1. ACharacter vs APawn — When to Use Which

| Attribute | `APawn` | `ACharacter` |
|-----------|---------|--------------|
| Built-in Components | None (minimal setup) | `CapsuleComponent`, `CharacterMovementComponent`, `SkeletalMeshComponent` included |
| Movement System | Must implement manually | `UCharacterMovementComponent` supports walking/running/jumping/falling/swimming/flying out of the box |
| Best Suited For | Vehicles, drones, RTS units, custom physics | Humanoid characters, RPG players, NPCs |
| Network Replication | Must handle manually | `CharacterMovementComponent` has built-in network prediction and correction |

> **For an RPG project, use `ACharacter`.** It provides walking/running/jumping by default and handles movement-related network replication automatically.

### 2. UCharacterMovementComponent Key Properties

```
MaxWalkSpeed        Maximum walking speed (default: 600 cm/s)
JumpZVelocity       Initial vertical velocity for jumps (default: 420 cm/s)
GravityScale        Gravity multiplier (1.0 = default gravity, 2.0 = double)
AirControl          Degree of directional control while airborne (0.0–1.0, default 0.05)
BrakingDecelerationWalking   Ground deceleration
GroundFriction      Ground friction coefficient
MaxAcceleration     Maximum acceleration
```

Common tuning patterns for RPG characters:
- **Heavy Warrior**: `MaxWalkSpeed=450`, `JumpZVelocity=350`, `AirControl=0.02`
- **Agile Rogue**: `MaxWalkSpeed=700`, `JumpZVelocity=550`, `AirControl=0.3`
- **Mage (Levitation)**: `GravityScale=0.6`, `AirControl=0.8`

### 3. Spring Arm + Camera (Third-Person Camera Setup)

```
[Character]
  └─ CapsuleComponent (Root)
       ├─ SkeletalMesh
       └─ SpringArmComponent
             └─ CameraComponent
```

**SpringArmComponent Key Settings:**
- `TargetArmLength`: Distance to the camera (typically 300–500 for RPGs)
- `bUsePawnControlRotation = true`: Camera rotates with the controller rotation (mouse)
- `SocketOffset`: Offset the camera behind the shoulder (e.g., `FVector(0, 50, 80)`)
- `bDoCollisionTest = true`: Prevents the camera from clipping through walls

**Character Rotation Settings (Important!):**
```cpp
// Make the character face the movement direction, not the camera direction
bUseControllerRotationYaw = false;
GetCharacterMovement()->bOrientRotationToMovement = true;
GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
```

### 4. Animation Blueprint Basics

**Anim Graph**: A node graph that determines the final pose. Connects State Machines, Blend Spaces, and more.

**State Machine**: A structure that defines state transitions
```
[Idle] ──(Speed > 0)──→ [Walk/Run]
  ↑                          │
  └──(Speed == 0)────────────┘
  
[Walk/Run] ──(IsInAir)──→ [Jump/Fall]
[Jump/Fall] ──(!IsInAir)──→ [Land] ──(auto)──→ [Idle]
```

**Blend Space 1D**: Automatically blends between multiple animations along a single axis (e.g., Speed)
- Axis: `Speed` (0 – 600)
- 0 = Idle pose
- 200 = Walk animation
- 600 = Run animation
- Intermediate values are interpolated automatically by the engine

### 5. Fetching Character Data in AnimBP

In an AnimBP (a `UAnimInstance` subclass in C++), you retrieve character velocity, falling state, etc. with this pattern:

```cpp
// NativeInitializeAnimation — runs once
APawn* Pawn = TryGetPawnOwner();
ACharacter* Character = Cast<ACharacter>(Pawn);

// NativeUpdateAnimation — runs every frame
float Speed = Character->GetVelocity().Size();
bool bIsInAir = Character->GetCharacterMovement()->IsFalling();
bool bIsAccelerating = Character->GetCharacterMovement()->GetCurrentAcceleration().Size() > 0.f;
```

---

## Practice Guide

### Step 1: Create a C++ Character Class
1. In the UE5 Editor, go to **Tools → New C++ Class → Character**
2. Name it `RPGCharacter` (example code: `examples/RPGCharacter.h`, `examples/RPGCharacter.cpp`)
3. Add SpringArm + Camera components in the constructor
4. Implement movement/jump/sprint functions

### Step 2: Extend with Blueprint
1. Create a **Blueprint Class** with `RPGCharacter` as the parent → `BP_RPGCharacter`
2. Assign a character mesh to the SkeletalMesh
3. Connect an Animation Blueprint

### Step 3: Create a Blend Space 1D
1. **Content Browser → Animation → Blend Space 1D**
2. Axis: `Speed` (0 – 600)
3. Place Idle (0), Walk (200), and Run (600) animations

### Step 4: Create an Animation Blueprint
1. **Content Browser → Animation → Animation Blueprint** (select skeleton)
2. Add a **State Machine** to the AnimGraph
3. Connect the Blend Space 1D to the Locomotion state
4. Set `RPGAnimInstance` C++ class as the parent (example: `examples/RPGAnimInstance.h`, `.cpp`)

### Step 5: Set Up State Machine Transition Rules
- Idle → Locomotion: `Speed > 0`
- Locomotion → Idle: `Speed == 0`
- Any → JumpFall: `bIsInAir == true`
- JumpFall → Land: `bIsInAir == false`

---

## C++ Code Walkthrough

### RPGCharacter.h / .cpp (see `examples/`)

**Constructor Highlights:**
```cpp
// Create Spring Arm — acts as a camera boom
SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
SpringArmComp->SetupAttachment(RootComponent);
SpringArmComp->TargetArmLength = 400.f;
SpringArmComp->bUsePawnControlRotation = true;
```
- `CreateDefaultSubobject` can only be called inside a constructor
- `SetupAttachment` establishes the component hierarchy
- `bUsePawnControlRotation = true` makes the spring arm rotate with mouse movement

**Movement Function:**
```cpp
void ARPGCharacter::MoveForward(float Value)
{
    // Extract only the Yaw rotation from the controller → use as movement direction
    const FRotator Rotation = Controller->GetControlRotation();
    const FRotator YawRotation(0, Rotation.Yaw, 0);
    const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
    AddMovementInput(Direction, Value);
}
```
- `GetControlRotation()`: The current rotation of the mouse-controlled controller
- Why extract only Yaw: Even if the camera looks up or down, the character should move horizontally
- `AddMovementInput()`: The `CharacterMovementComponent` handles the actual movement

**Sprint:**
```cpp
void ARPGCharacter::StartSprint()
{
    GetCharacterMovement()->MaxWalkSpeed = MoveSpeed * SprintMultiplier;
}
```
- Dynamically changing `MaxWalkSpeed` immediately updates the maximum speed
- Can be extended to consume stamina when sprinting by integrating with a stamina system

### RPGAnimInstance.h / .cpp (see `examples/`)

**NativeInitializeAnimation:**
- `TryGetPawnOwner()` retrieves the Pawn that owns this AnimInstance
- `Cast<ACharacter>` safely casts to ACharacter → returns nullptr on failure
- Caching the result avoids casting every frame

**NativeUpdateAnimation:**
- If `DeltaSeconds` is 0, no update is needed (e.g., editor preview)
- `GetVelocity().Size()` → Magnitude of the 3D velocity vector = current scalar speed
- `IsFalling()` → Whether the character is airborne (includes both jumping and falling)
- `GetCurrentAcceleration().Size() > 0` → Whether there is input (currently accelerating)

---

## Checklist

- [ ] Can you explain the difference between `ACharacter` and `APawn`?
- [ ] Do you know what `MaxWalkSpeed`, `JumpZVelocity`, `GravityScale`, and `AirControl` each control in `UCharacterMovementComponent`?
- [ ] Can you set up Spring Arm + Camera components in a C++ constructor?
- [ ] Do you understand the relationship between `bOrientRotationToMovement` and `bUseControllerRotationYaw`?
- [ ] Can you explain how `AddMovementInput()` works?
- [ ] Can you implement sprinting by modifying `MaxWalkSpeed`?
- [ ] Do you know what a Blend Space 1D is and how it blends based on the Speed axis?
- [ ] Can you set up state transition conditions in a State Machine?
- [ ] Do you understand the pattern of retrieving the character from `UAnimInstance` using `TryGetPawnOwner()`?
- [ ] Can you calculate Speed, bIsInAir, and bIsAccelerating in `NativeUpdateAnimation`?
