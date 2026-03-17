// InventoryComponent.h
// Actor component managing an array-based inventory with stacking and slot lookup

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ItemBase.h"
#include "InventoryComponent.generated.h"

// Represents a single inventory slot holding item data and current quantity
USTRUCT(BlueprintType)
struct FInventorySlot
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	FItemData ItemData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 Quantity = 0;

	bool IsEmpty() const
	{
		return !ItemData.IsValid() || Quantity <= 0;
	}
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryChanged);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class YOURPROJECT_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInventoryComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 MaxSlots = 20;

	UPROPERTY(BlueprintAssignable, Category = "Inventory|Events")
	FOnInventoryChanged OnInventoryChanged;

	// Attempts to add an item; returns true if at least one was added
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool AddItem(FItemData Item, int32 Quantity);

	// Removes quantity of an item by ID; returns true if successful
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool RemoveItem(FName ItemID, int32 Quantity);

	// Returns the slot index containing the given ItemID, or INDEX_NONE (-1) if not found
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 FindSlot(FName ItemID) const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	const TArray<FInventorySlot>& GetSlots() const { return Slots; }

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TArray<FInventorySlot> Slots;

	int32 FindEmptySlot() const;
};
