# UE5 C++ Common Patterns Cheatsheet

A reference of core patterns that appear repeatedly in UE5 C++ development.

---

## Delegate / Event Pattern

Delegates are UE5's version of function pointers. The backbone of event-driven architecture.

### Dynamic Multicast Delegate (BP-Compatible)

The most versatile delegate type — can also be bound in Blueprints.

```cpp
// ── Declaration (typically at the top of the header file, outside the class) ──

// No parameters
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeathSignature);

// One parameter
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
    FOnHealthChanged, float, NewHealth);

// Two parameters
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FOnDamageReceived, float, Damage, AActor*, DamageCauser);
```

```cpp
// ── Property declaration inside the class ──
UCLASS()
class AMyCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintAssignable, Category = "Events")
    FOnHealthChanged OnHealthChanged;

    UPROPERTY(BlueprintAssignable, Category = "Events")
    FOnDeathSignature OnDeath;
};
```

```cpp
// ── Broadcasting ──
void AMyCharacter::ApplyDamage(float Damage)
{
    CurrentHP = FMath::Clamp(CurrentHP - Damage, 0.f, MaxHP);
    OnHealthChanged.Broadcast(CurrentHP);

    if (CurrentHP <= 0.f)
    {
        OnDeath.Broadcast();
    }
}
```

```cpp
// ── Binding (C++) ──
void AMyHUD::BeginPlay()
{
    Super::BeginPlay();

    AMyCharacter* Player = Cast<AMyCharacter>(GetOwningPawn());
    if (Player)
    {
        Player->OnHealthChanged.AddDynamic(this, &AMyHUD::HandleHealthChanged);
    }
}

UFUNCTION()
void AMyHUD::HandleHealthChanged(float NewHealth)
{
    HPBar->SetPercent(NewHealth / MaxHealth);
}
```

### Non-Dynamic Delegate (C++ Only)

Used when Blueprint compatibility is not needed. Lighter and faster.

```cpp
// Declaration
DECLARE_DELEGATE(FOnInventoryUpdated);
DECLARE_DELEGATE_OneParam(FOnItemAdded, FName /* ItemID */);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnQuestComplete, int32 /* QuestID */);

// Binding
FOnItemAdded OnItemAdded;
OnItemAdded.BindUObject(this, &UInventoryComp::HandleItemAdded);

// Execution
OnItemAdded.ExecuteIfBound(ItemID);

// Multicast
FOnQuestComplete OnQuestComplete;
OnQuestComplete.AddUObject(this, &AQuestManager::HandleQuestComplete);
OnQuestComplete.Broadcast(QuestID);
```

### BindUFunction (Name-Based Binding)

```cpp
FScriptDelegate Delegate;
Delegate.BindUFunction(this, FName("OnButtonClicked"));
Button->OnClicked.Add(Delegate);
```

---

## Timer Pattern

A pattern for calling functions after a delay or at regular intervals.

### Basic Timer

```cpp
// ── Header ──
FTimerHandle CooldownTimerHandle;

UFUNCTION()
void OnCooldownFinished();

// ── Implementation ──
void AMyCharacter::StartCooldown(float Duration)
{
    GetWorldTimerManager().SetTimer(
        CooldownTimerHandle,  // Handle (needed for cancellation)
        this,                 // Target object
        &AMyCharacter::OnCooldownFinished,  // Callback
        Duration,             // Delay in seconds
        false                 // bLoop: false = once, true = repeat
    );
}

void AMyCharacter::OnCooldownFinished()
{
    bCanAttack = true;
    UE_LOG(LogTemp, Display, TEXT("Cooldown finished!"));
}
```

### Looping Timer

```cpp
// Executes every 0.5 seconds
GetWorldTimerManager().SetTimer(
    RegenTimerHandle,
    this,
    &AMyCharacter::RegenerateHP,
    0.5f,   // Interval
    true    // Loop
);

void AMyCharacter::RegenerateHP()
{
    CurrentHP = FMath::Min(CurrentHP + 2.f, MaxHP);
    if (CurrentHP >= MaxHP)
    {
        GetWorldTimerManager().ClearTimer(RegenTimerHandle);
    }
}
```

### Lambda Timer

```cpp
FTimerHandle TempHandle;
GetWorldTimerManager().SetTimer(TempHandle, [this]()
{
    UE_LOG(LogTemp, Display, TEXT("3 seconds elapsed"));
}, 3.f, false);
```

### Timer Control

```cpp
// Cancel a timer
GetWorldTimerManager().ClearTimer(CooldownTimerHandle);

// Check if active
bool bActive = GetWorldTimerManager().IsTimerActive(CooldownTimerHandle);

// Remaining time
float Remaining = GetWorldTimerManager().GetTimerRemaining(CooldownTimerHandle);

// Elapsed time
float Elapsed = GetWorldTimerManager().GetTimerElapsed(CooldownTimerHandle);
```

### Cooldown System Example

```cpp
UCLASS()
class UCooldownComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    void StartCooldown(FName AbilityID, float Duration);
    bool IsOnCooldown(FName AbilityID) const;
    float GetRemainingCooldown(FName AbilityID) const;

private:
    TMap<FName, FTimerHandle> ActiveCooldowns;
};

void UCooldownComponent::StartCooldown(FName AbilityID, float Duration)
{
    FTimerHandle& Handle = ActiveCooldowns.FindOrAdd(AbilityID);

    GetWorld()->GetTimerManager().SetTimer(Handle, [this, AbilityID]()
    {
        ActiveCooldowns.Remove(AbilityID);
    }, Duration, false);
}

bool UCooldownComponent::IsOnCooldown(FName AbilityID) const
{
    const FTimerHandle* Handle = ActiveCooldowns.Find(AbilityID);
    return Handle && GetWorld()->GetTimerManager().IsTimerActive(*Handle);
}
```

---

## Async Pattern

### Execute on GameThread

Used to schedule work on the GameThread from another thread.

```cpp
AsyncTask(ENamedThreads::GameThread, [this]()
{
    // Safely update UI on the GameThread
    HPWidget->SetPercent(NewHP / MaxHP);
});
```

### FRunnable — Background Thread

Run heavy computations on a separate thread.

```cpp
class FPathfindingTask : public FRunnable
{
public:
    virtual bool Init() override { return true; }

    virtual uint32 Run() override
    {
        // Heavy pathfinding calculation here
        // ...
        // Notify game thread when done
        AsyncTask(ENamedThreads::GameThread, [this]()
        {
            OnPathFound.ExecuteIfBound(ResultPath);
        });
        return 0;
    }

    virtual void Stop() override { bShouldStop = true; }

private:
    FThreadSafeBool bShouldStop = false;
    DECLARE_DELEGATE_OneParam(FOnPathFound, const TArray<FVector>&);
    FOnPathFound OnPathFound;
};

// Start the thread
FRunnableThread* Thread = FRunnableThread::Create(
    new FPathfindingTask(), TEXT("PathfindingThread"));
```

### Async Asset Loading — StreamableManager

Load assets asynchronously without level loading.

```cpp
// ── Header ──
UPROPERTY(EditAnywhere, Category = "Assets")
TSoftObjectPtr<UStaticMesh> MeshToLoad;

// ── Implementation ──
void AMyActor::LoadMeshAsync()
{
    FStreamableManager& Streamable = UAssetManager::GetStreamableManager();

    Streamable.RequestAsyncLoad(
        MeshToLoad.ToSoftObjectPath(),
        FStreamableDelegate::CreateUObject(this, &AMyActor::OnMeshLoaded)
    );
}

void AMyActor::OnMeshLoaded()
{
    UStaticMesh* Mesh = MeshToLoad.Get();
    if (Mesh)
    {
        MeshComponent->SetStaticMesh(Mesh);
    }
}
```

### Latent Action (Blueprint Delay, etc.)

The C++ implementation behind Blueprint nodes like Delay and MoveTo.

```cpp
UFUNCTION(BlueprintCallable, Category = "Ability",
    meta = (Latent, LatentInfo = "LatentInfo"))
void WaitForCooldown(float Duration, FLatentActionInfo LatentInfo);
```

---

## Spawning Pattern

### Basic SpawnActor

```cpp
FActorSpawnParameters SpawnParams;
SpawnParams.Owner = this;
SpawnParams.SpawnCollisionHandlingOverride =
    ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

AProjectile* Projectile = GetWorld()->SpawnActor<AProjectile>(
    ProjectileClass,       // UClass* or TSubclassOf<>
    SpawnLocation,         // FVector
    SpawnRotation,         // FRotator
    SpawnParams
);
```

### SpawnActorDeferred — Pre-Spawn Configuration

Used when you need to set properties before spawning. `BeginPlay` is not called until `FinishSpawning`.

```cpp
AEnemy* Enemy = GetWorld()->SpawnActorDeferred<AEnemy>(
    EnemyClass,
    SpawnTransform,
    this,        // Owner
    nullptr,     // Instigator
    ESpawnActorCollisionHandlingMethod::AlwaysSpawn
);

// Set initial values before BeginPlay
Enemy->EnemyLevel = 10;
Enemy->bIsBoss = true;
Enemy->LootTable = BossLootTable;

// BeginPlay is called at this point
Enemy->FinishSpawning(SpawnTransform);
```

### FActorSpawnParameters Key Options

| Field | Description |
|-------|-------------|
| `Owner` | The owner of the spawned actor |
| `Instigator` | The gameplay instigator (for damage tracking) |
| `Name` | Specify the actor name (for debugging) |
| `SpawnCollisionHandlingOverride` | Collision handling method |
| `bNoFail` | If true, always spawn even if there's a collision |

---

## Component Pattern

### Constructor Creation — CreateDefaultSubobject

Only usable in the constructor. Registers the component with the CDO (Class Default Object).

```cpp
AMyCharacter::AMyCharacter()
{
    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetupAttachment(RootComponent);

    InteractionComp = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionSphere"));
    InteractionComp->SetupAttachment(RootComponent);
    InteractionComp->SetSphereRadius(200.f);
}
```

### Runtime Dynamic Creation — NewObject + RegisterComponent

Used to dynamically add components at runtime (after the constructor).

```cpp
void AMyActor::AddDynamicComponent()
{
    UParticleSystemComponent* FX = NewObject<UParticleSystemComponent>(this);
    FX->SetupAttachment(RootComponent);
    FX->SetTemplate(HealEffect);
    FX->RegisterComponent();  // Register with the world — must be called
}
```

### Component Search

```cpp
// Find the first component of a specific type
UInventoryComponent* Inv = Actor->FindComponentByClass<UInventoryComponent>();

// Find all components of a type
TArray<UStaticMeshComponent*> Meshes;
Actor->GetComponents<UStaticMeshComponent>(Meshes);
```

---

## Cast Pattern

### Cast\<T\>() — Safe Cast

Returns `nullptr` on failure. The most commonly used cast.

```cpp
void AMyActor::OnOverlapBegin(AActor* OtherActor)
{
    AMyCharacter* Player = Cast<AMyCharacter>(OtherActor);
    if (Player)
    {
        Player->AddGold(100);
    }
}
```

### CastChecked\<T\>() — Debug-Only Cast

Crashes on failure. Use for casts that should never fail (for catching bugs during development).

```cpp
AMyGameMode* GM = CastChecked<AMyGameMode>(GetWorld()->GetAuthGameMode());
```

### IsA\<T\>() — Type Check Only

Used when you only need to check the type without casting.

```cpp
if (Actor->IsA<AEnemy>())
{
    // This is an enemy, but we don't need the casted pointer
    EnemyCount++;
}

// Also works with UClass pointers
if (Actor->IsA(AEnemy::StaticClass()))
{
    // ...
}
```

### TSubclassOf\<T\> — Type-Safe Class Reference

Restricts selection in the editor to subclasses of a specific class.

```cpp
UPROPERTY(EditDefaultsOnly, Category = "Spawning")
TSubclassOf<AEnemy> EnemyClass;

void ASpawner::SpawnEnemy()
{
    if (EnemyClass)
    {
        GetWorld()->SpawnActor<AEnemy>(EnemyClass, SpawnTransform);
    }
}
```

### Interface Cast

```cpp
// Check and call a C++ interface
if (Actor->Implements<UInteractable>())
{
    IInteractable::Execute_Interact(Actor, this);
}

// Or via Cast
IInteractable* Interactable = Cast<IInteractable>(Actor);
if (Interactable)
{
    Interactable->Interact(this);
}
```

---

## Summary

| Pattern | Key Functions/Macros | Primary Use |
|---------|----------------------|-------------|
| **Delegate** | `DECLARE_DYNAMIC_MULTICAST_DELEGATE`, `Broadcast` | Event-driven communication |
| **Timer** | `SetTimer`, `ClearTimer` | Delayed execution, repeated execution, cooldowns |
| **Async** | `AsyncTask`, `FRunnable`, `RequestAsyncLoad` | Async processing, asset loading |
| **Spawning** | `SpawnActor`, `SpawnActorDeferred` | Runtime actor creation |
| **Component** | `CreateDefaultSubobject`, `NewObject`+`RegisterComponent` | Component creation and attachment |
| **Cast** | `Cast<T>`, `CastChecked<T>`, `IsA<T>`, `TSubclassOf` | Safe type conversion |
