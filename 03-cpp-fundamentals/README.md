# 03 — UE5 C++ Fundamentals

## Learning Objectives

By the end of this chapter you will be able to:

- Understand UE5's class hierarchy (`UObject` → `AActor` → `APawn` → `ACharacter`).
- Explain the difference between `UActorComponent` and `USceneComponent`.
- Understand the roles of the `UCLASS`, `USTRUCT`, and `UENUM` macros.
- Use the key specifiers for `UPROPERTY` and `UFUNCTION`.
- Write the standard `.h` / `.cpp` file structure for a UE5 C++ class.
- Configure module dependencies in a `.Build.cs` file.
- Study the reference code in `examples/MyActor.h/cpp` and `examples/MyComponent.h/cpp`.

---

## Key Concepts

### Class Hierarchy

```
UObject
 ├── AActor                  ← Base unit that can be placed in a level
 │    ├── APawn              ← Can be possessed by a Controller
 │    │    └── ACharacter    ← Bipedal character (includes CharacterMovement)
 │    ├── APlayerController  ← Handles player input
 │    └── AGameModeBase      ← Manages game rules
 ├── UActorComponent         ← Component without a transform (logic only)
 │    └── USceneComponent    ← Component with a transform
 │         ├── UStaticMeshComponent
 │         ├── USkeletalMeshComponent
 │         └── UPointLightComponent
 └── USubsystem              ← Singleton service pattern
```

### Component Comparison

| | UActorComponent | USceneComponent |
|------|----------------|-----------------|
| Transform (position, rotation, scale) | ❌ None | ✅ Yes |
| Can attach to other components | ❌ | ✅ |
| Use case | Pure logic (inventory, stats, etc.) | Anything that exists in world space (meshes, lights, etc.) |

### Key Macros

#### UCLASS

Placed above a class declaration to enable reflection.

```cpp
UCLASS(Blueprintable, ClassGroup=(Custom))
class MYPROJECT_API AMyActor : public AActor
```

| Specifier | Description |
|-----------|-------------|
| `Blueprintable` | Can be subclassed in Blueprints |
| `NotBlueprintable` | Cannot be subclassed in Blueprints |
| `Abstract` | Cannot be instantiated (pure base class) |
| `ClassGroup=(Name)` | Group classification in the editor |
| `meta=(BlueprintSpawnableComponent)` | Can be added as a component in Blueprints |

#### UPROPERTY

```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Stats", meta=(ClampMin="0.0"))
float Health = 100.0f;
```

| Specifier | Description |
|-----------|-------------|
| `EditAnywhere` | Editable everywhere in the editor (defaults + instances) |
| `EditDefaultsOnly` | Editable only in the class defaults |
| `EditInstanceOnly` | Editable only on placed instances |
| `VisibleAnywhere` | Displayed as read-only |
| `BlueprintReadWrite` | Get and Set accessible from Blueprints |
| `BlueprintReadOnly` | Only Get accessible from Blueprints |
| `Category="Name"` | Category grouping in the Details panel |
| `meta=(ClampMin, ClampMax)` | Restricts the value range in the editor |
| `Replicated` | Marked for network replication |

#### UFUNCTION

```cpp
UFUNCTION(BlueprintCallable, Category="Combat")
void ApplyDamage(float Amount);
```

| Specifier | Description |
|-----------|-------------|
| `BlueprintCallable` | Callable from Blueprints (has an exec pin) |
| `BlueprintPure` | Returns a value with no exec pin |
| `BlueprintImplementableEvent` | Declared in C++, implemented in Blueprints |
| `BlueprintNativeEvent` | Default C++ implementation, overridable in Blueprints |
| `Server` | Executes on the server (RPC) |
| `Client` | Executes on the client (RPC) |
| `NetMulticast` | Executes on all clients |

#### USTRUCT / UENUM

```cpp
USTRUCT(BlueprintType)
struct FCharacterStats
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float MaxHealth = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Attack = 10.0f;
};

UENUM(BlueprintType)
enum class ECharacterState : uint8
{
    Idle     UMETA(DisplayName="Idle"),
    Running  UMETA(DisplayName="Running"),
    Attacking UMETA(DisplayName="Attacking"),
    Dead     UMETA(DisplayName="Dead")
};
```

---

## Practice Guide

### 1. .h / .cpp File Structure

#### Header File (.h) — Basic Structure

```cpp
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h"  // always the last #include

UCLASS(Blueprintable)
class MYPROJECT_API AMyActor : public AActor
{
    GENERATED_BODY()

public:
    AMyActor();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

private:
    // private members
};
```

> **Rules:**
> - `#pragma once` is always the first line
> - `.generated.h` is always the last `#include`
> - Class name prefixes: `A` (Actor), `U` (Object/Component), `F` (struct), `E` (enum), `I` (interface)
> - The `MYPROJECT_API` macro handles DLL export/import

#### Source File (.cpp) — Basic Structure

```cpp
#include "MyActor.h"

AMyActor::AMyActor()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AMyActor::BeginPlay()
{
    Super::BeginPlay();
}

void AMyActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}
```

### 2. .Build.cs Module Configuration

Module dependencies are managed in `Source/MyProject/MyProject.Build.cs`.

```csharp
using UnrealBuildTool;

public class MyProject : ModuleRules
{
    public MyProject(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput"
        });

        PrivateDependencyModuleNames.AddRange(new string[] { });
    }
}
```

- **PublicDependencyModuleNames**: Modules referenced in this module's public headers
- **PrivateDependencyModuleNames**: Modules referenced only in .cpp files
- You must add entries here when using new plugins or modules

### 3. Creating C++ Classes from the Editor

1. In the UE5 editor menu: **Tools → New C++ Class**
2. Select a parent class: Actor, Character, ActorComponent, etc.
3. Specify the class name and path — the `.h` / `.cpp` files are auto-generated
4. The IDE will automatically reload the project

> **Manual creation:** If you create files manually, right-click the `.uproject` file → **Generate Visual Studio project files** to refresh the solution.

### 4. The CreateDefaultSubobject Pattern

The core pattern for initializing components in the constructor.

```cpp
AMyActor::AMyActor()
{
    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    RootComponent = MeshComp;

    LightComp = CreateDefaultSubobject<UPointLightComponent>(TEXT("LightComp"));
    LightComp->SetupAttachment(RootComponent);
}
```

- `CreateDefaultSubobject<T>(NAME)` can only be called in the constructor.
- `TEXT("Name")` is the component's internal name and must be unique.
- `SetupAttachment(Parent)` builds the component hierarchy.

### 5. Logging with UE_LOG

```cpp
UE_LOG(LogTemp, Warning, TEXT("Health is now: %f"), Health);
```

| Log Level | Description |
|-----------|-------------|
| `Display` | General information (white) |
| `Warning` | Warning (yellow) |
| `Error` | Error (red) |
| `Fatal` | Fatal error → crash |

View logs in the editor's **Output Log** (Window → Output Log).

---

## C++ Code Walkthrough

### examples/MyActor.h / MyActor.cpp

`AMyActor` is a custom Actor that demonstrates:

- Setting a **`UStaticMeshComponent`** as the RootComponent for visual representation
- Exposing a **`UPointLightComponent`** with VisibleAnywhere (read-only in the editor)
- Exposing a **`Health`** variable with `BlueprintReadWrite` for Blueprint read/write access
- Exposing an **`ApplyDamage(float Amount)`** function with `BlueprintCallable`
- Calling `Destroy()` to remove the actor when health drops to zero or below

**Key patterns:**
1. Create components in the constructor → `CreateDefaultSubobject`
2. Initialization logic in `BeginPlay` → `UE_LOG`
3. Gameplay functions that modify state → conditional branching → result handling

### examples/MyComponent.h / MyComponent.cpp

`UMyComponent` is a custom ActorComponent that demonstrates:

- The **`BlueprintSpawnableComponent`** meta specifier to allow adding the component in the editor
- Exposing a **`Speed`** variable with `EditAnywhere`
- **`Activate()` / `Deactivate()`** functions for controlling behavior
- Moving the owning actor forward in `TickComponent` only when `bIsActive` is true

**Key patterns:**
1. Components attach to actors to **modularize** functionality
2. Use `GetOwner()` to access the owning actor
3. Use `AddActorWorldOffset` to move the owning actor

---

## Checklist

- [ ] Can explain the `UObject` → `AActor` → `APawn` → `ACharacter` hierarchy.
- [ ] Know the difference between `UActorComponent` and `USceneComponent`.
- [ ] Can use the `UCLASS`, `UPROPERTY`, and `UFUNCTION` macros.
- [ ] Can use key specifiers like `EditAnywhere`, `BlueprintReadWrite`, and `BlueprintCallable`.
- [ ] Follow the correct include order in `.h` files: `#pragma once`, `CoreMinimal.h`, `.generated.h` last.
- [ ] Can add module dependencies in `.Build.cs`.
- [ ] Can initialize components in the constructor with `CreateDefaultSubobject`.
- [ ] Can output log messages with `UE_LOG`.
- [ ] Can read `examples/MyActor.h/cpp` and explain the role of each macro.
- [ ] Can read `examples/MyComponent.h/cpp` and explain the component pattern.
- [ ] Can create a C++ class from the editor or manually.
