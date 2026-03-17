# 10 — Save / Load System

## Learning Objectives

By the end of this chapter, you will be able to:

- Define your own save data by inheriting from `USaveGame`.
- Save and load game data to/from disk using `UGameplayStatics` Save/Load functions.
- Manage multiple save slots and display metadata (player name, level, play time, etc.).
- Serialize custom structs using the `SaveGame` UPROPERTY flag.
- Save and restore the transforms and states of actors placed in the world.

---

## Core Concepts

| Term | Description |
|------|-------------|
| **USaveGame** | The standard base class for save data in UE5. Fields declared with `UPROPERTY` are automatically serialized |
| **SaveGameToSlot** | `UGameplayStatics::SaveGameToSlot(SaveObject, SlotName, UserIndex)` — writes a save object to disk |
| **LoadGameFromSlot** | `UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex)` — restores a save object from disk |
| **DoesSaveGameExist** | `UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex)` — checks whether a slot exists |
| **AsyncSaveGameToSlot** | Saves large data asynchronously to prevent frame drops |
| **SaveGame flag** | `UPROPERTY(SaveGame)` — includes the property in the serialization target |
| **FTransform** | A struct that holds Location + Rotation + Scale in one package |
| **Save Slot** | A string key that identifies a save file. Managed as `"Slot_0"`, `"Slot_1"`, etc. |

---

## Hands-On Guide

### 1. Creating a USaveGame Subclass

In UE5, create a new class via **Add C++ Class → select USaveGame as the parent**.

Declare the data to save using `UPROPERTY`.

```cpp
UCLASS()
class URPGSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY()
    FString PlayerName;

    UPROPERTY()
    int32 PlayerLevel;

    UPROPERTY()
    float CurrentHP;

    UPROPERTY()
    float MaxHP;

    UPROPERTY()
    FTransform PlayerTransform;

    UPROPERTY()
    TArray<FInventorySlotSaveData> InventoryData;
};
```

> **Note:** See [examples/RPGSaveGame.h](examples/RPGSaveGame.h) and [examples/RPGSaveGame.cpp](examples/RPGSaveGame.cpp) for the full code.

### 2. What Should You Save?

Common data to save in an RPG:

| Category | Examples |
|----------|----------|
| **Player Stats** | HP, MP, level, experience, stat points |
| **Inventory** | Item ID, quantity, equipped status |
| **Quest Progress** | Active quest IDs, completed quest list, current step |
| **World State** | Opened doors, destroyed objects, NPC dialogue flags |
| **Player Position** | FTransform (location + rotation) |
| **Metadata** | Save timestamp, total play time, screenshot |

### 3. Saving — SaveGameToSlot

```cpp
URPGSaveGame* SaveData = Cast<URPGSaveGame>(
    UGameplayStatics::CreateSaveGameObject(URPGSaveGame::StaticClass()));

// Fill save data from current game state
SaveData->PlayerName = TEXT("Hero");
SaveData->PlayerLevel = 15;
SaveData->CurrentHP = Character->GetCurrentHP();
SaveData->PlayerTransform = Character->GetActorTransform();

// Write to disk
bool bSuccess = UGameplayStatics::SaveGameToSlot(SaveData, TEXT("Slot_0"), 0);
```

### 4. Loading — LoadGameFromSlot

```cpp
if (UGameplayStatics::DoesSaveGameExist(TEXT("Slot_0"), 0))
{
    URPGSaveGame* LoadedData = Cast<URPGSaveGame>(
        UGameplayStatics::LoadGameFromSlot(TEXT("Slot_0"), 0));

    if (LoadedData)
    {
        Character->SetCurrentHP(LoadedData->CurrentHP);
        Character->SetActorTransform(LoadedData->PlayerTransform);
        // Restore inventory, quests, etc.
    }
}
```

### 5. Async Save

For large save data (e.g., a massive open world), use async saving to avoid blocking the main thread.

```cpp
UGameplayStatics::AsyncSaveGameToSlot(
    SaveData,
    TEXT("Slot_0"),
    0,
    FAsyncSaveGameToSlotDelegate::CreateUObject(
        this, &AMyGameMode::OnSaveCompleted)
);

void AMyGameMode::OnSaveCompleted(const FString& SlotName, int32 UserIndex, bool bSuccess)
{
    UE_LOG(LogTemp, Display, TEXT("Save to %s: %s"),
        *SlotName, bSuccess ? TEXT("OK") : TEXT("FAILED"));
}
```

### 6. Managing Multiple Save Slots

When implementing a save selection screen, it's convenient to include metadata in each slot.

```cpp
// Save metadata stored in the save object itself
UPROPERTY()
FString PlayerName;

UPROPERTY()
int32 PlayerLevel;

UPROPERTY()
FDateTime SaveDateTime;

UPROPERTY()
float TotalPlayTime;
```

In the slot list UI, iterate through each slot, check its existence, and display its metadata.

```cpp
for (int32 i = 0; i < MaxSlots; ++i)
{
    FString SlotName = FString::Printf(TEXT("Slot_%d"), i);

    if (UGameplayStatics::DoesSaveGameExist(SlotName, 0))
    {
        URPGSaveGame* SlotData = Cast<URPGSaveGame>(
            UGameplayStatics::LoadGameFromSlot(SlotName, 0));
        // Display: SlotData->PlayerName, PlayerLevel, SaveDateTime
    }
}
```

### 7. Serializing Custom Structs

A combination of `USTRUCT(BlueprintType)` and `UPROPERTY()` enables automatic serialization. No custom serializer implementation is needed.

```cpp
USTRUCT(BlueprintType)
struct FInventorySlotSaveData
{
    GENERATED_BODY()

    UPROPERTY()
    FName ItemID;

    UPROPERTY()
    int32 Quantity;
};
```

### 8. Saving World Actor State

To save the state of actors placed in the world (chests, doors, switches, etc.), assign each a unique ID and record them in a `TMap` within the save data.

```cpp
// In save game class
UPROPERTY()
TMap<FName, FTransform> ActorTransforms;

UPROPERTY()
TMap<FName, bool> ActorStates; // e.g., door open/closed

// When saving
for (TActorIterator<AInteractableActor> It(GetWorld()); It; ++It)
{
    SaveData->ActorTransforms.Add(It->GetActorID(), It->GetActorTransform());
    SaveData->ActorStates.Add(It->GetActorID(), It->IsActivated());
}
```

### 9. Save File Location

In UE5, save files are stored by default at the following paths:

| Platform | Path |
|----------|------|
| **Windows** | `%LocalAppData%/ProjectName/Saved/SaveGames/` |
| **Mac** | `~/Library/Application Support/ProjectName/Saved/SaveGames/` |
| **Linux** | `~/.config/ProjectName/Saved/SaveGames/` |

The file extension is `.sav` and the format is binary.

---

## C++ Code Walkthrough

The full code files are located in the `examples/` folder.

| File | Description |
|------|-------------|
| [RPGSaveGame.h](examples/RPGSaveGame.h) | USaveGame subclass header — declares data fields and helper functions to save |
| [RPGSaveGame.cpp](examples/RPGSaveGame.cpp) | Constructor default initialization, static helper implementation for SaveProgress / LoadProgress |

### Key Points

- **FInventorySlotSaveData**: Bundles item ID + quantity into a `USTRUCT` and stores them in a `TArray`.
- **SaveProgress / LoadProgress**: Implemented as static helper functions so they can be called from anywhere — GameInstance, GameMode, UI, etc.
- The workflow is: create an instance with `CreateSaveGameObject`, populate it with data, then write it with `SaveGameToSlot`.

---

## Checklist

- [ ] Created a custom save class inheriting from `USaveGame`.
- [ ] Declared player stats (HP, MP, level) with `UPROPERTY`.
- [ ] Defined the `FInventorySlotSaveData` struct and saved inventory using a `TArray`.
- [ ] Can save data to disk with `SaveGameToSlot`.
- [ ] Can restore data with `LoadGameFromSlot`.
- [ ] Check slot existence with `DoesSaveGameExist` before loading.
- [ ] Displayed metadata (name, level, save time) in the save slot selection UI.
- [ ] Saved and restored the player's position (FTransform) on load.
- [ ] Tested async saving (`AsyncSaveGameToSlot`).
- [ ] Saved and restored world actor states (e.g., door open/closed).
