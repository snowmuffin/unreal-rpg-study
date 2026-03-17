// RPGSaveGame.h — USaveGame subclass for RPG save/load data

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "RPGSaveGame.generated.h"

/**
 * Lightweight struct representing a single inventory slot in saved data.
 */
USTRUCT(BlueprintType)
struct FInventorySlotSaveData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, SaveGame)
	FName ItemID;

	UPROPERTY(BlueprintReadWrite, SaveGame)
	int32 Quantity;

	FInventorySlotSaveData()
		: ItemID(NAME_None)
		, Quantity(0)
	{
	}

	FInventorySlotSaveData(FName InItemID, int32 InQuantity)
		: ItemID(InItemID)
		, Quantity(InQuantity)
	{
	}
};

/**
 * Main save game object for the RPG project.
 * Holds all persistent player data that survives between sessions.
 */
UCLASS()
class URPGSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	URPGSaveGame();

	// ── Player Identity ──

	UPROPERTY(BlueprintReadWrite, Category = "Save Data|Player")
	FString PlayerName;

	UPROPERTY(BlueprintReadWrite, Category = "Save Data|Player")
	int32 PlayerLevel;

	// ── Player Stats ──

	UPROPERTY(BlueprintReadWrite, Category = "Save Data|Stats")
	float CurrentHP;

	UPROPERTY(BlueprintReadWrite, Category = "Save Data|Stats")
	float MaxHP;

	UPROPERTY(BlueprintReadWrite, Category = "Save Data|Stats")
	float CurrentMana;

	UPROPERTY(BlueprintReadWrite, Category = "Save Data|Stats")
	float MaxMana;

	// ── World State ──

	UPROPERTY(BlueprintReadWrite, Category = "Save Data|World")
	FTransform PlayerTransform;

	// ── Inventory ──

	UPROPERTY(BlueprintReadWrite, Category = "Save Data|Inventory")
	TArray<FInventorySlotSaveData> InventoryData;

	// ── Metadata ──

	UPROPERTY(BlueprintReadWrite, Category = "Save Data|Meta")
	FDateTime SaveDateTime;

	UPROPERTY(BlueprintReadWrite, Category = "Save Data|Meta")
	float TotalPlayTime;

	// ── Static Helpers ──

	/**
	 * Serialize and write save data to the given slot.
	 * @return true if the save succeeded
	 */
	static bool SaveProgress(URPGSaveGame* SaveData, const FString& SlotName, int32 UserIndex = 0);

	/**
	 * Load save data from the given slot.
	 * @return valid pointer on success, nullptr if the slot does not exist
	 */
	static URPGSaveGame* LoadProgress(const FString& SlotName, int32 UserIndex = 0);
};
