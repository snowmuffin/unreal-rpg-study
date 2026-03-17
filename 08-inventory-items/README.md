# 08. Inventory & Item System

## Learning Objectives

- Design item data using `UPrimaryDataAsset`
- Classify item types (Weapon, Armor, Consumable, QuestItem, Misc) with an enum
- Understand the differences between DataTable and Data Asset and choose appropriately for each situation
- Implement a `UActorComponent`-based inventory system
- Design a stack system (consumable stacking) and equipment slot system
- Create item pickup actors and implement the flow for acquiring items in the world

---

## Key Concepts

### 1. Item Data Design

The core principle of an RPG item system is **separating data from logic**. Static item data (name, description, icon, etc.) is managed through Data Assets, while runtime state (quantity, enhancement level, etc.) is managed through structs.

```
[Item Data Structure]
FItemData (USTRUCT)
├── ItemID (FName): Unique identifier
├── DisplayName (FText): Display name
├── Description (FText): Description
├── Type (EItemType): Item category
├── Rarity (EItemRarity): Rarity tier
├── MaxStack (int32): Maximum stack size
├── Value (float): Stat modifier value
├── Icon (UTexture2D*): UI icon
└── WorldMesh (TSubclassOf<AActor>): World placement mesh
```

### 2. Item Types and Rarity

**Item Types (EItemType):**

| Type | Description | MaxStack Example |
|------|-------------|------------------|
| `Weapon` | Weapons (swords, bows, staves) | 1 |
| `Armor` | Armor (helmets, chest pieces, leggings) | 1 |
| `Consumable` | Consumables (potions, food) | 99 |
| `QuestItem` | Quest items | 1 |
| `Misc` | Miscellaneous (materials, junk) | 99 |

**Item Rarity (EItemRarity):**

| Tier | Color (Convention) | Description |
|------|--------------------|-------------|
| `Common` | White | Common |
| `Uncommon` | Green | Uncommon |
| `Rare` | Blue | Rare |
| `Epic` | Purple | Epic |
| `Legendary` | Orange | Legendary |

### 3. DataTable vs Data Asset

UE5 provides two approaches for managing item data.

| Comparison | DataTable | Data Asset |
|------------|-----------|------------|
| **Base Class** | `FTableRowBase` struct | `UPrimaryDataAsset` |
| **Storage** | Table importable from CSV/JSON | Individual asset files |
| **Best For** | Large volumes of similar data (hundreds of items) | Complex individual items (with unique logic) |
| **Editor Editing** | Row-based editing in the table editor | Per-asset detail panel editing |
| **Reference Method** | `FDataTableRowHandle` | Direct asset reference |
| **Blueprint Access** | `GetDataTableRow` | Standard asset reference |
| **AssetManager Integration** | Limited | Can override `GetPrimaryAssetId()` |

**Selection Criteria:**
- Managing hundreds or more items in bulk → **DataTable**
- Each item has unique Blueprint logic → **Data Asset**
- Designers manage data via CSV/spreadsheet → **DataTable**
- Async loading via AssetManager → **Data Asset**

#### DataTable Struct Example

```cpp
USTRUCT(BlueprintType)
struct FItemTableRow : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FText DisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    EItemType Type;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 MaxStack;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    TSoftObjectPtr<UTexture2D> Icon;
};
```

### 4. Inventory System Structure

The inventory is implemented as a `UActorComponent` so it can be attached to any character.

```
UInventoryComponent
├── Slots: TArray<FInventorySlot>  // Inventory slot array
├── MaxSlots: int32 (default 20)
├── AddItem(FItemData, Quantity) → bool
├── RemoveItem(ItemID, Quantity) → bool
├── FindSlot(ItemID) → int32
├── GetSlots() → const TArray<FInventorySlot>&
└── OnInventoryChanged (Delegate)
```

**FInventorySlot struct:**

```cpp
USTRUCT(BlueprintType)
struct FInventorySlot
{
    FItemData ItemData;   // Item information
    int32 Quantity;       // Current quantity
};
```

### 5. Stack System

Stackable items like consumables accumulate in the same slot.

**AddItem logic flow:**

```
AddItem(ItemData, Quantity)
│
├─ Search for existing slot via FindSlot(ItemID)
│   ├─ Slot exists & Quantity < MaxStack
│   │   └─ Add quantity to existing slot (overflow goes to a new slot)
│   │
│   └─ No slot found or slot is full
│       └─ Find an empty slot
│           ├─ Empty slot available → Place in new slot
│           └─ No empty slot → Return false (inventory full)
│
└─ Broadcast OnInventoryChanged
```

### 6. Equipment Slot System

```
Equipment Slots
├── Weapon      → Weapon
├── Head        → Helmet/Headgear
├── Body        → Chest armor/Breastplate
├── Legs        → Leg guards
└── Accessory   → Rings/Necklaces/Trinkets
```

When equipping an item, the existing item in that slot is returned to the inventory, and the character's stats are modified based on the new item's `Value`.

→ Example code: [examples/ItemBase.h](examples/ItemBase.h), [examples/InventoryComponent.h](examples/InventoryComponent.h), [examples/InventoryComponent.cpp](examples/InventoryComponent.cpp)

---

## Practice Guide

### Practice 1: Creating Item Data Assets

1. **Define FItemData Struct**
   - Define `EItemType`, `EItemRarity`, `FItemData` in `ItemBase.h`
   - Use `UTexture2D*` for the icon and `TSubclassOf<AActor>` for the world mesh reference

2. **Create URPGItemAsset**
   - Inherit from `UPrimaryDataAsset`
   - Override `GetPrimaryAssetId()` → integrate with AssetManager
   - Create an `RPGItemAsset` Blueprint in the editor and fill in the data

3. **Create Test Items (Editor)**
   - `DA_IronSword`: Weapon, Common, ATK +15
   - `DA_HealthPotion`: Consumable, Common, MaxStack 99, HP +50
   - `DA_DragonScale`: QuestItem, Epic

### Practice 2: Implementing the Inventory Component

1. **Create InventoryComponent**
   - Define the `FInventorySlot` struct
   - Use a `TArray<FInventorySlot>` slot array
   - Implement `AddItem()`, `RemoveItem()`, `FindSlot()`

2. **Attach to Character**
   ```cpp
   UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
   UInventoryComponent* InventoryComponent;
   ```

3. **Create Item Pickup Actor**
   ```cpp
   // Item pickup actor placed in the world
   UCLASS()
   class AItemPickup : public AActor
   {
       UPROPERTY(EditAnywhere)
       FItemData ItemData;

       UPROPERTY(EditAnywhere)
       int32 Quantity = 1;

       void OnOverlap(/* ... */);
   };
   ```
   - Sphere Collision + Static Mesh
   - `OnComponentBeginOverlap` → call the player's `InventoryComponent->AddItem()`
   - Destroy the pickup actor on success

### Practice 3: Equipment System

1. **Design Equipment Slot Structure**
   ```cpp
   UPROPERTY()
   TMap<EEquipmentSlot, FItemData> EquippedItems;
   ```

2. **Equip/Unequip Functions**
   - `EquipItem()`: Check slot → move existing equipment to inventory → equip new item → apply stats
   - `UnequipItem()`: Check inventory space → unequip item → remove stats

---

## C++ Code Walkthrough

### ItemBase.h Structure

```
EItemType (Enum)
├── Weapon, Armor, Consumable, QuestItem, Misc

EItemRarity (Enum)
├── Common, Uncommon, Rare, Epic, Legendary

FItemData (Struct)
├── ItemID: Unique identifier
├── DisplayName: Display name (localization-ready FText)
├── Description: Item description
├── Type: Item category
├── Rarity: Rarity tier
├── MaxStack: Maximum stack size
├── Value: Stat modifier value (attack, defense, etc.)
├── Icon: UI icon texture
└── WorldMesh: Mesh actor class for world placement

URPGItemAsset (Data Asset)
├── ItemData: Contains FItemData
└── GetPrimaryAssetId(): Returns ID for AssetManager
```

→ Full code: [examples/ItemBase.h](examples/ItemBase.h)

### InventoryComponent Key Logic

**AddItem flow:**

```cpp
bool AddItem(FItemData Item, int32 Quantity)
{
    // 1. Check if stacking is possible in an existing slot
    int32 SlotIndex = FindSlot(Item.ItemID);
    if (SlotIndex != INDEX_NONE)
    {
        // Add quantity if within MaxStack
        Slots[SlotIndex].Quantity += Quantity;
        // ... handle MaxStack overflow
    }
    // 2. Find a new empty slot
    // 3. Broadcast delegate
}
```

**FindSlot logic:**

```cpp
int32 FindSlot(FName ItemID)
{
    for (int32 i = 0; i < Slots.Num(); i++)
    {
        if (Slots[i].ItemData.ItemID == ItemID)
            return i;
    }
    return INDEX_NONE; // -1
}
```

→ Full code: [examples/InventoryComponent.h](examples/InventoryComponent.h) / [examples/InventoryComponent.cpp](examples/InventoryComponent.cpp)

### Key Code Points

**1. UPrimaryDataAsset's GetPrimaryAssetId()**

Returns a unique ID so that the `AssetManager` can recognize and asynchronously load this asset.

```cpp
FPrimaryAssetId URPGItemAsset::GetPrimaryAssetId() const
{
    // Register under the "RPGItem" type, using ItemID as the name
    return FPrimaryAssetId("RPGItem", GetFName());
}
```

**2. FText vs FString vs FName**

| Type | Purpose | Localization |
|------|---------|--------------|
| `FName` | Identifier (hash-based, fast comparison) | No |
| `FString` | General string manipulation | No |
| `FText` | UI display (localization-ready) | Yes |

Item `ItemID` uses `FName`, while `DisplayName` and `Description` use `FText`.

**3. Delegate-Based UI Binding**

```cpp
// Update UI when inventory changes
InventoryComponent->OnInventoryChanged.AddDynamic(
    this, &UInventoryWidget::RefreshSlots
);
```

---

## Checklist

- [ ] Can you define the `EItemType` and `EItemRarity` enums?
- [ ] Can you design the `FItemData` struct with the necessary item information?
- [ ] Can you create an item Data Asset by inheriting from `UPrimaryDataAsset`?
- [ ] Can you override `GetPrimaryAssetId()` to integrate with the AssetManager?
- [ ] Can you explain the difference between DataTable and Data Asset and determine when to use each?
- [ ] Can you write a DataTable struct that inherits from `FTableRowBase`?
- [ ] Can you create a `UActorComponent`-based inventory component?
- [ ] Can you implement stacking logic in the `AddItem()` function?
- [ ] Can you handle quantity reduction and slot removal in the `RemoveItem()` function?
- [ ] Can you search for a specific item slot using `FindSlot()`?
- [ ] Can you declare and broadcast an `FOnInventoryChanged` delegate?
- [ ] Can you create an item pickup actor that acquires items via overlap events?
- [ ] Can you design the equip/unequip flow for an equipment slot system?

---

## References

- [UE5 Official Docs - Data Assets](https://docs.unrealengine.com/5.0/en-US/data-assets-in-unreal-engine/)
- [UE5 Official Docs - Data Tables](https://docs.unrealengine.com/5.0/en-US/data-driven-gameplay-elements-in-unreal-engine/)
- [UE5 Official Docs - Asset Manager](https://docs.unrealengine.com/5.0/en-US/asset-management-in-unreal-engine/)
