// InventoryComponent.cpp
// Inventory logic: add/remove items with stacking, slot search, and change notification

#include "InventoryComponent.h"

UInventoryComponent::UInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();

	Slots.SetNum(MaxSlots);
}

bool UInventoryComponent::AddItem(FItemData Item, int32 Quantity)
{
	if (!Item.IsValid() || Quantity <= 0)
	{
		return false;
	}

	int32 RemainingQuantity = Quantity;

	// Try stacking onto existing slots with the same item
	for (int32 i = 0; i < Slots.Num() && RemainingQuantity > 0; i++)
	{
		if (Slots[i].ItemData.ItemID == Item.ItemID)
		{
			int32 SpaceAvailable = Item.MaxStack - Slots[i].Quantity;
			if (SpaceAvailable > 0)
			{
				int32 AmountToAdd = FMath::Min(RemainingQuantity, SpaceAvailable);
				Slots[i].Quantity += AmountToAdd;
				RemainingQuantity -= AmountToAdd;
			}
		}
	}

	// Place remaining quantity into empty slots
	while (RemainingQuantity > 0)
	{
		int32 EmptyIndex = FindEmptySlot();
		if (EmptyIndex == INDEX_NONE)
		{
			break;
		}

		int32 AmountToAdd = FMath::Min(RemainingQuantity, Item.MaxStack);
		Slots[EmptyIndex].ItemData = Item;
		Slots[EmptyIndex].Quantity = AmountToAdd;
		RemainingQuantity -= AmountToAdd;
	}

	bool bSuccess = RemainingQuantity < Quantity;
	if (bSuccess)
	{
		OnInventoryChanged.Broadcast();
	}
	return bSuccess;
}

bool UInventoryComponent::RemoveItem(FName ItemID, int32 Quantity)
{
	if (ItemID.IsNone() || Quantity <= 0)
	{
		return false;
	}

	int32 SlotIndex = FindSlot(ItemID);
	if (SlotIndex == INDEX_NONE)
	{
		return false;
	}

	Slots[SlotIndex].Quantity -= Quantity;

	if (Slots[SlotIndex].Quantity <= 0)
	{
		Slots[SlotIndex] = FInventorySlot();
	}

	OnInventoryChanged.Broadcast();
	return true;
}

int32 UInventoryComponent::FindSlot(FName ItemID) const
{
	for (int32 i = 0; i < Slots.Num(); i++)
	{
		if (Slots[i].ItemData.ItemID == ItemID && Slots[i].Quantity > 0)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

int32 UInventoryComponent::FindEmptySlot() const
{
	for (int32 i = 0; i < Slots.Num(); i++)
	{
		if (Slots[i].IsEmpty())
		{
			return i;
		}
	}
	return INDEX_NONE;
}
