# 09. AI and NPC Systems

## Learning Objectives

- Understand the role of `AAIController` and implement an AI controller
- Understand the components of a Behavior Tree (Root, Selector, Sequence, Decorator, Task)
- Set up a Blackboard to share data needed for AI decision-making
- Write custom BT Tasks (`UBTTaskNode`) in C++
- Understand the concept and usage of the EQS (Environment Query System)
- Implement visual and auditory detection using the AI Perception system
- Build an NPC with a Patrol → Detect → Chase → Attack → Return pattern

---

## Key Concepts

### 1. AAIController

`AAIController` serves as the "brain" for AI-controlled Pawns. Just as `APlayerController` handles player input, `AAIController` controls the Pawn through AI logic.

| Key Function | Description |
|-------------|-------------|
| `OnPossess(APawn*)` | Called when possessing a Pawn. Where BT initialization occurs |
| `OnUnPossess()` | Called when releasing possession of a Pawn |
| `RunBehaviorTree(UBehaviorTree*)` | Starts executing a Behavior Tree |
| `UseBlackboard(UBlackboardData*, UBlackboardComponent*&)` | Initializes the Blackboard |
| `MoveToActor()` / `MoveToLocation()` | Navigation-based movement |
| `GetBlackboardComponent()` | Returns the Blackboard component |

```cpp
void ARPGAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    if (BehaviorTreeAsset)
    {
        UBlackboardComponent* BBComp;
        UseBlackboard(BlackboardAsset, BBComp);
        RunBehaviorTree(BehaviorTreeAsset);
    }
}
```

### 2. Behavior Tree

A Behavior Tree is a system that represents AI decision-making as a tree structure. Each tick, it starts from the root, evaluates conditions, and executes the appropriate action.

#### Node Types

| Node Type | Role | Example |
|-----------|------|---------|
| **Root** | Entry point of the tree | (auto-generated) |
| **Composite: Selector** | Succeeds if any child succeeds (OR) | "Combat or Patrol" |
| **Composite: Sequence** | Succeeds only if all children succeed (AND) | "Find target → Move → Attack" |
| **Decorator** | Conditional execution (condition check) | "Is there a target?" |
| **Task** | Performs the actual action (leaf node) | "MoveTo", "Wait", "Attack" |
| **Service** | Periodic updates (background) | "Update target every 0.5s" |

#### Execution Flow Example

```
[Root]
└── [Selector] ─── "What action to take?"
    ├── [Sequence] ─── "Combat behavior" (Decorator: HasTarget?)
    │   ├── [Task] MoveToTarget
    │   └── [Task] Attack
    │
    ├── [Sequence] ─── "Search behavior" (Decorator: HasLastKnownLocation?)
    │   ├── [Task] MoveToLastLocation
    │   └── [Task] LookAround
    │
    └── [Sequence] ─── "Patrol behavior" (default)
        ├── [Task] FindPatrolPoint
        ├── [Task] MoveTo
        └── [Task] Wait(3s)
```

#### Node Return Values

| Return Value | Meaning |
|-------------|---------|
| `Succeeded` | Task completed successfully |
| `Failed` | Task failed |
| `InProgress` | Still in progress (asynchronous operation) |
| `Aborted` | Interrupted externally |

### 3. Blackboard

A Blackboard is a **shared data store** used by the Behavior Tree. The AI controller, BT Tasks, Perception system, and other components exchange information through the Blackboard.

| Key Type | Usage Example |
|----------|---------------|
| `Object` | Target actor (`TargetActor`) |
| `Vector` | Patrol location (`PatrolLocation`) |
| `Enum` | AI state (`State: Idle/Patrol/Chase/Attack`) |
| `Bool` | Condition flag (`bIsAlert`) |
| `Float` | Distance/time (`DistanceToTarget`) |

```cpp
// Set a Blackboard value
GetBlackboardComponent()->SetValueAsObject(TargetActorKey, DetectedActor);

// Read a Blackboard value
AActor* Target = Cast<AActor>(
    GetBlackboardComponent()->GetValueAsObject(TargetActorKey)
);
```

**It is best practice to manage Blackboard key names as static FName constants:**

```cpp
static const FName TargetActorKey = TEXT("TargetActor");
static const FName PatrolLocationKey = TEXT("PatrolLocation");
static const FName StateKey = TEXT("State");
```

### 4. Built-in BT Tasks

UE5 provides commonly used Tasks out of the box.

| Task | Description |
|------|-------------|
| `UBTTask_MoveTo` | Moves to a location/actor from the Blackboard |
| `UBTTask_Wait` | Waits for a specified duration |
| `UBTTask_RotateToFaceBBEntry` | Rotates to face a Blackboard target |
| `UBTTask_PlaySound` | Plays a sound |
| `UBTTask_PlayAnimation` | Plays an animation |
| `UBTTask_RunEQSQuery` | Runs an EQS query |

### 5. Custom BT Task (C++)

You can create custom Tasks in C++ by inheriting from `UBTTaskNode`.

```cpp
UCLASS()
class UBTTask_FindPlayer : public UBTTaskNode
{
    GENERATED_BODY()

    virtual EBTNodeResult::Type ExecuteTask(
        UBehaviorTreeComponent& OwnerComp,
        uint8* NodeMemory
    ) override;

    virtual FString GetStaticDescription() const override;
};
```

**ExecuteTask return values:**
- `EBTNodeResult::Succeeded` — Completed immediately
- `EBTNodeResult::Failed` — Failed
- `EBTNodeResult::InProgress` — Asynchronous operation in progress (must call `FinishLatentTask()` later)

→ Example code: [examples/BTTask_FindPlayer.h](examples/BTTask_FindPlayer.h), [examples/BTTask_FindPlayer.cpp](examples/BTTask_FindPlayer.cpp)

### 6. EQS (Environment Query System)

EQS is a system that analyzes the environment to find optimal locations or targets.

| Component | Description |
|-----------|-------------|
| **Generator** | Generates candidate locations/targets (grid, circle, around actors) |
| **Test** | Scores each candidate (distance, line of sight, trace) |
| **Context** | Reference point (querier, target, etc.) |

**Usage examples:**
- Finding patrol points: Random reachable locations within a radius
- Finding cover: Nearest position not visible to the enemy
- Searching for items: Nearest uncollected item

```
EQS Query: "Find Patrol Point"
├── Generator: Points on Pathing Grid (radius 1000)
├── Test: Distance (prefer closer to Self)
├── Test: PathExist (reachable locations only)
└── Test: Trace (not behind walls)
```

### 7. AI Perception System

The Perception system acts as the AI's sensory organs for detecting the surrounding environment.

| Sense | Class | Detection Target |
|-------|-------|-----------------|
| **Sight** | `UAISense_Sight` | Actors within the field of view |
| **Hearing** | `UAISense_Hearing` | Noise events |
| **Damage** | `UAISense_Damage` | When damage is received |
| **Touch** | `UAISense_Touch` | Physical contact |
| **Team** | `UAISense_Team` | Team-based detection |

#### Sight Sense Configuration

```cpp
UAISenseConfig_Sight* SightConfig = NewObject<UAISenseConfig_Sight>();
SightConfig->SightRadius = 1500.0f;           // Maximum detection range
SightConfig->LoseSightRadius = 2000.0f;       // Range at which sight is lost
SightConfig->PeripheralVisionAngleDegrees = 60.0f; // Field of view (half-angle)
SightConfig->DetectionByAffiliation.bDetectEnemies = true;
SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
SightConfig->DetectionByAffiliation.bDetectFriendlies = false;
```

#### Perception Event Handling

```cpp
// Bind to the Perception component's delegate
PerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(
    this, &ARPGAIController::OnTargetPerceptionUpdated
);

void ARPGAIController::OnTargetPerceptionUpdated(
    AActor* Actor, FAIStimulus Stimulus)
{
    if (Stimulus.WasSuccessfullySensed())
    {
        // Target detected → set in Blackboard
        GetBlackboardComponent()->SetValueAsObject(TargetActorKey, Actor);
    }
    else
    {
        // Target lost → clear from Blackboard
        GetBlackboardComponent()->ClearValue(TargetActorKey);
    }
}
```

→ Example code: [examples/RPGAIController.h](examples/RPGAIController.h), [examples/RPGAIController.cpp](examples/RPGAIController.cpp)

---

## Practice Guide

### Practice 1: Basic AI Controller Setup

1. **Create ARPGAIController**
   - Inherit from `AAIController`
   - Declare `BehaviorTreeAsset` and `BlackboardAsset` properties
   - Initialize the Blackboard and run the BT in `OnPossess()`

2. **Create Blackboard Asset (Editor)**
   - Create the `BB_EnemyNPC` Blackboard
   - Add keys: `TargetActor` (Object), `PatrolLocation` (Vector), `State` (Enum)

3. **Create Behavior Tree Asset (Editor)**
   - Create `BT_EnemyNPC`
   - Link Blackboard: `BB_EnemyNPC`

4. **Assign AI Controller to NPC Character**
   ```cpp
   // In the NPC Character constructor
   AIControllerClass = ARPGAIController::StaticClass();
   AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
   ```

### Practice 2: Patrol → Chase → Attack Behavior Tree

Behavior Tree structure:

```
[Root]
└── [Selector]
    ├── [Sequence] "Combat"
    │   ├── [Decorator] Blackboard: TargetActor IsSet
    │   ├── [Task] MoveTo (TargetActor)
    │   └── [Task] CustomTask_Attack
    │
    └── [Sequence] "Patrol"
        ├── [Task] BTTask_FindPatrolPoint
        ├── [Task] MoveTo (PatrolLocation)
        └── [Task] Wait (3~5s)
```

### Practice 3: AI Perception Setup

1. **Add Perception Component**
   - Create `UAIPerceptionComponent`
   - Configure `UAISenseConfig_Sight` (detection radius 1500, field of view 60 degrees)

2. **Handle Perception Events**
   - Bind `OnTargetPerceptionUpdated`
   - On detection: set `TargetActor` in the Blackboard
   - On loss: clear `TargetActor` from the Blackboard

3. **Add Hearing Detection (Optional)**
   - Configure `UAISenseConfig_Hearing`
   - Generate noise via `ReportNoiseEvent()`

### Practice 4: Writing a Custom BT Task

1. **Implement BTTask_FindPlayer**
   - Inherit from `UBTTaskNode`
   - Call `UGameplayStatics::GetPlayerPawn()` in `ExecuteTask()`
   - Set the player reference in the Blackboard
   - Set the editor display name via `GetNodeName()`

2. **Implement BTTask_FindPatrolPoint**
   - Search for a random reachable point using `NavigationSystem`
   - Use `UNavigationSystemV1::GetRandomReachablePointInRadius()`
   - Set `PatrolLocation` in the Blackboard

---

## C++ Code Walkthrough

### RPGAIController Structure

```
ARPGAIController
├── Properties
│   ├── BehaviorTreeAsset (UBehaviorTree*): BT asset to execute
│   ├── BlackboardAsset (UBlackboardData*): Blackboard data
│   └── PerceptionComponent (UAIPerceptionComponent*): Perception component
├── Overrides
│   └── OnPossess(): Initialize Blackboard + run BT
├── Functions
│   ├── SetupPerceptionSystem(): Configure sight sense
│   └── OnTargetPerceptionUpdated(): Handle detection/loss events
└── Static Keys
    ├── TargetActorKey: "TargetActor"
    ├── PatrolLocationKey: "PatrolLocation"
    └── StateKey: "State"
```

→ Full code: [examples/RPGAIController.h](examples/RPGAIController.h) / [examples/RPGAIController.cpp](examples/RPGAIController.cpp)

### BTTask_FindPlayer Structure

```
UBTTask_FindPlayer
├── Properties
│   └── TargetKey (FBlackboardKeySelector): BB key to store the result
├── Overrides
│   ├── ExecuteTask(): Find player → store in BB
│   └── GetNodeName(): Editor display name
└── Logic
    └── GetPlayerPawn(World, 0) → SetValueAsObject
```

→ Full code: [examples/BTTask_FindPlayer.h](examples/BTTask_FindPlayer.h) / [examples/BTTask_FindPlayer.cpp](examples/BTTask_FindPlayer.cpp)

### Key Code Points

**1. AI Initialization in OnPossess**

`OnPossess()` is called when the AI controller takes possession of a Pawn. At this point, the Blackboard must be initialized and the Behavior Tree started.

```cpp
void ARPGAIController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);
    if (BehaviorTreeAsset && BlackboardAsset)
    {
        UseBlackboard(BlackboardAsset, /*out*/ BlackboardComp);
        RunBehaviorTree(BehaviorTreeAsset);
    }
}
```

**2. Perception System Affiliation**

Detection targets are filtered by team affiliation. By implementing `IGenericTeamAgentInterface` and setting a Team ID, enemy/ally classification is handled automatically.

```cpp
SightConfig->DetectionByAffiliation.bDetectEnemies = true;
SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
SightConfig->DetectionByAffiliation.bDetectFriendlies = false;
```

**3. FBlackboardKeySelector**

A property type that allows selecting a Blackboard key from the editor in custom BT Tasks.

```cpp
UPROPERTY(EditAnywhere, Category = "Blackboard")
FBlackboardKeySelector TargetKey;

// Usage
OwnerComp.GetBlackboardComponent()->SetValueAsObject(
    TargetKey.SelectedKeyName, PlayerPawn
);
```

---

## Checklist

- [ ] Can you explain the role of `AAIController` and how it differs from `APlayerController`?
- [ ] Can you write the Blackboard initialization and BT execution code in `OnPossess()`?
- [ ] Can you explain the difference between Selector and Sequence in a Behavior Tree?
- [ ] Do you understand the role and usage of Decorators?
- [ ] Can you set Blackboard keys and read/write their values?
- [ ] Can you use built-in BT Tasks (MoveTo, Wait, etc.)?
- [ ] Can you create a custom Task in C++ by inheriting from `UBTTaskNode`?
- [ ] Can you correctly use the `ExecuteTask()` return values (`Succeeded`, `Failed`, `InProgress`)?
- [ ] Can you explain the roles of Generator, Test, and Context in EQS?
- [ ] Can you configure `UAIPerceptionComponent` to implement sight detection?
- [ ] Do you understand the key parameters of `UAISenseConfig_Sight`?
- [ ] Can you handle detection and loss events in the `OnTargetPerceptionUpdated` callback?
- [ ] Can you design a BT with a Patrol → Detect → Chase → Attack → Return flow?

---

## References

- [UE5 Official Docs - AI Controller](https://docs.unrealengine.com/5.0/en-US/ai-controller-in-unreal-engine/)
- [UE5 Official Docs - Behavior Trees](https://docs.unrealengine.com/5.0/en-US/behavior-tree-in-unreal-engine/)
- [UE5 Official Docs - EQS](https://docs.unrealengine.com/5.0/en-US/environment-query-system-in-unreal-engine/)
- [UE5 Official Docs - AI Perception](https://docs.unrealengine.com/5.0/en-US/ai-perception-in-unreal-engine/)
