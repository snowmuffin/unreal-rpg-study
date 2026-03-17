# UE5 C++ Macro Cheatsheet

A reference of frequently used macros and specifiers in UE5 C++ development.

---

## UCLASS() Specifiers

Used above a class declaration to register it with the Unreal reflection system.

| Specifier | Description |
|-----------|-------------|
| `Blueprintable` | Allows this class to be inherited in Blueprints |
| `BlueprintType` | Allows this class to be used as a Blueprint variable type |
| `NotBlueprintable` | Prevents Blueprint inheritance (blocks inherited Blueprintable) |
| `Abstract` | Cannot be instantiated. Base class only |
| `MinimalAPI` | Minimizes header inclusion when this class is used from other modules |
| `meta=(...)` | Specifies editor-related metadata |

```cpp
// Blueprintable + BlueprintType: allows both BP inheritance and use as variable type
UCLASS(Blueprintable, BlueprintType)
class MYGAME_API ABaseEnemy : public ACharacter
{
    GENERATED_BODY()
};

// Abstract: cannot be instantiated directly, must be subclassed
UCLASS(Abstract)
class MYGAME_API ABaseItem : public AActor
{
    GENERATED_BODY()
};
```

---

## UPROPERTY() Specifiers

Used on member variables to control editor exposure, Blueprint access, replication, and more.

### Editor Visibility

| Specifier | Editable? | Scope |
|-----------|-----------|-------|
| `VisibleAnywhere` | Read-only | Defaults + Instances |
| `VisibleDefaultsOnly` | Read-only | Defaults (CDO) only |
| `VisibleInstanceOnly` | Read-only | Instances only |

```cpp
// Visible everywhere but not editable — ideal for component references
UPROPERTY(VisibleAnywhere, Category = "Components")
UStaticMeshComponent* MeshComp;
```

### Editor Edit

| Specifier | Editable? | Scope |
|-----------|-----------|-------|
| `EditAnywhere` | Read/Write | Defaults + Instances |
| `EditDefaultsOnly` | Read/Write | Defaults (CDO) only |
| `EditInstanceOnly` | Read/Write | Instances only |

```cpp
// Editable everywhere in the editor — ideal for balancing values
UPROPERTY(EditAnywhere, Category = "Stats")
float MaxHP = 100.f;

// Editable only in class defaults, locked on individual instances
UPROPERTY(EditDefaultsOnly, Category = "Config")
TSubclassOf<AProjectile> ProjectileClass;
```

### Blueprint Access

| Specifier | Description |
|-----------|-------------|
| `BlueprintReadOnly` | Read-only in BP |
| `BlueprintReadWrite` | Read/Write in BP |

```cpp
UPROPERTY(BlueprintReadOnly, Category = "Stats")
int32 CurrentLevel;

UPROPERTY(BlueprintReadWrite, Category = "Stats")
float CurrentHP;
```

### Category and meta

```cpp
// Category: groups properties in the editor Details panel
UPROPERTY(EditAnywhere, Category = "Combat|Melee")
float MeleeDamage;

// AllowPrivateAccess: makes a private member accessible in BP
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats",
    meta = (AllowPrivateAccess = "true"))
float Stamina;

// ClampMin/ClampMax: restricts the value range in the editor
UPROPERTY(EditAnywhere, Category = "Stats",
    meta = (ClampMin = "0.0", ClampMax = "1.0"))
float CriticalChance;

// BindWidget: auto-binds to a UMG widget with the same name
UPROPERTY(meta = (BindWidget))
UTextBlock* HPText;

// ExposeOnSpawn: exposed as a pin when using SpawnActor
UPROPERTY(BlueprintReadWrite, meta = (ExposeOnSpawn = "true"))
int32 SpawnLevel;
```

### Replication

```cpp
// Automatic server → client synchronization
UPROPERTY(Replicated)
float Health;

// Calls a callback function when the value changes
UPROPERTY(ReplicatedUsing = OnRep_Health)
float Health;

void OnRep_Health();
```

> **Note:** When using `Replicated`, you must register it with the `DOREPLIFETIME` macro inside `GetLifetimeReplicatedProps`.

### Lifecycle

| Specifier | Description |
|-----------|-------------|
| `Transient` | Excluded from serialization — not saved and initialized to default on load |
| `SaveGame` | Included in USaveGame serialization |

```cpp
UPROPERTY(Transient)
float TimeSinceLastHit;

UPROPERTY(SaveGame)
int32 PlayerLevel;
```

---

## UFUNCTION() Specifiers

Used on member functions to define Blueprint exposure and network RPCs.

### Blueprint-Related

| Specifier | Description |
|-----------|-------------|
| `BlueprintCallable` | Callable from BP as a function node |
| `BlueprintPure` | A pure function with no execution pin (e.g., getters) |
| `BlueprintImplementableEvent` | Declared in C++, implemented in BP |
| `BlueprintNativeEvent` | Default C++ implementation + overridable in BP |

```cpp
// Callable from BP
UFUNCTION(BlueprintCallable, Category = "Combat")
void Attack();

// Pure function — returns a value without an execution pin
UFUNCTION(BlueprintPure, Category = "Stats")
float GetHealthPercent() const;

// Declaration only in C++, implementation in BP
UFUNCTION(BlueprintImplementableEvent, Category = "Events")
void OnLevelUp(int32 NewLevel);

// Default C++ implementation + BP override
UFUNCTION(BlueprintNativeEvent, Category = "Events")
void OnDeath();
void OnDeath_Implementation();
```

### Network RPC

| Specifier | Direction | Description |
|-----------|-----------|-------------|
| `Server` | Client → Server | Executes on the server |
| `Client` | Server → Owning Client | Executes on the owning client |
| `NetMulticast` | Server → All Clients | Executes on all clients |
| `Reliable` | — | Guaranteed delivery (TCP-like) |
| `Unreliable` | — | No delivery guarantee, fast (UDP-like) |

```cpp
// Client requests an attack on the server
UFUNCTION(Server, Reliable, WithValidation)
void ServerRequestAttack();

// Server requests all clients to play a hit effect
UFUNCTION(NetMulticast, Unreliable)
void MulticastPlayHitEffect(FVector Location);

// Server sends a UI update only to the owning client
UFUNCTION(Client, Reliable)
void ClientUpdateHUD(float NewHP);
```

### Category and meta

```cpp
UFUNCTION(BlueprintCallable, Category = "Inventory",
    meta = (DisplayName = "Add Item To Bag"))
bool AddItem(FName ItemID, int32 Count);
```

---

## USTRUCT() and UENUM()

### USTRUCT

```cpp
USTRUCT(BlueprintType)
struct FItemData
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FName ItemID;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 StackCount;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Weight;
};
```

- `BlueprintType` — can be used as a variable in BP.
- `GENERATED_BODY()` — must be placed on the first line of the struct body.
- Members must also be declared with `UPROPERTY()` to be included in reflection and serialization.

### UENUM

```cpp
UENUM(BlueprintType)
enum class EItemRarity : uint8
{
    Common      UMETA(DisplayName = "Common"),
    Uncommon    UMETA(DisplayName = "Uncommon"),
    Rare        UMETA(DisplayName = "Rare"),
    Epic        UMETA(DisplayName = "Epic"),
    Legendary   UMETA(DisplayName = "Legendary")
};
```

- `BlueprintType` — can be used as an enum variable in BP.
- `UMETA(DisplayName = "...")` — customizes the display name shown in the editor/BP.

---

## Other Important Macros

### GENERATED_BODY()

Required in every `UCLASS` and `USTRUCT`. Auto-generates the reflection boilerplate code.

```cpp
UCLASS()
class AMyActor : public AActor
{
    GENERATED_BODY()    // Must be on the first line of the body
public:
    AMyActor();
};
```

### Super::

Used to call a parent class function. In UE5, the `GENERATED_BODY()` macro automatically defines the `Super` type.

```cpp
void AMyCharacter::BeginPlay()
{
    Super::BeginPlay();   // Calls ACharacter::BeginPlay()
    // custom init ...
}
```

### UE_LOG()

Outputs messages to the console and Output Log.

```cpp
// Basic usage — LogTemp category
UE_LOG(LogTemp, Display, TEXT("Game started"));
UE_LOG(LogTemp, Warning, TEXT("HP is low: %f"), CurrentHP);
UE_LOG(LogTemp, Error, TEXT("Item %s not found"), *ItemName);

// FString must be dereferenced with the * operator to get TCHAR*
FString Name = TEXT("Warrior");
UE_LOG(LogTemp, Display, TEXT("Player: %s"), *Name);
```

### check(), ensure(), verify()

| Macro | Behavior on failure | Included in build |
|-------|---------------------|-------------------|
| `check(expr)` | Crash (assertion) | Development/Debug only |
| `ensure(expr)` | Log output + callstack, execution continues | All builds |
| `verify(expr)` | Crash (assertion), expression is always evaluated | All builds |

```cpp
check(Weapon != nullptr);

if (ensure(InventoryComp))
{
    InventoryComp->AddItem(ItemID);
}
```

### DECLARE_DYNAMIC_MULTICAST_DELEGATE

Declares a multicast delegate that can be bound in Blueprints.

```cpp
// No parameters
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);

// One parameter
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChanged, float, NewHealth);

// Two parameters
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDamageReceived, float, Damage, AActor*, Instigator);

// Usage inside a class
UPROPERTY(BlueprintAssignable, Category = "Events")
FOnHealthChanged OnHealthChanged;

// Broadcasting
OnHealthChanged.Broadcast(CurrentHP);
```

### TEXT() Macro

Converts a string literal to a platform-independent `TCHAR` array. Should be used for all string literals in UE5.

```cpp
FString Message = TEXT("Hello, Unreal!");
FName Tag = TEXT("Enemy");
UE_LOG(LogTemp, Display, TEXT("Value: %d"), 42);
```

---

## Summary Table

| Macro | Purpose | Required? |
|-------|---------|-----------|
| `UCLASS()` | Registers a class with the reflection system | Required for UObject-derived classes |
| `UPROPERTY()` | Registers a property with the reflection system | Required for GC, serialization, and editor exposure |
| `UFUNCTION()` | Registers a function with the reflection system | Required for BP exposure and RPCs |
| `USTRUCT()` | Registers a struct with the reflection system | Required for BP usage and serialization |
| `UENUM()` | Registers an enum with the reflection system | Required for BP usage |
| `GENERATED_BODY()` | Generates reflection boilerplate | Required for UCLASS/USTRUCT |
| `TEXT()` | TCHAR string literal | Recommended for all string literals |
| `UE_LOG()` | Log output | For debugging |
| `check()` | Debug assertion | For fatal condition checks |
| `ensure()` | Soft assertion (execution continues) | For non-fatal condition checks |
