// ItemBase.h
// Item data structures: enums, data struct, and primary data asset for the RPG item system

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Engine/Texture2D.h"
#include "ItemBase.generated.h"

// Defines the functional category of an item
UENUM(BlueprintType)
enum class EItemType : uint8
{
	Weapon      UMETA(DisplayName = "Weapon"),
	Armor       UMETA(DisplayName = "Armor"),
	Consumable  UMETA(DisplayName = "Consumable"),
	QuestItem   UMETA(DisplayName = "Quest Item"),
	Misc        UMETA(DisplayName = "Miscellaneous")
};

// Defines item rarity, typically mapped to UI color coding
UENUM(BlueprintType)
enum class EItemRarity : uint8
{
	Common      UMETA(DisplayName = "Common"),
	Uncommon    UMETA(DisplayName = "Uncommon"),
	Rare        UMETA(DisplayName = "Rare"),
	Epic        UMETA(DisplayName = "Epic"),
	Legendary   UMETA(DisplayName = "Legendary")
};

// Core item data used by both inventory slots and data assets
USTRUCT(BlueprintType)
struct FItemData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FName ItemID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item", meta = (MultiLine = true))
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	EItemType Type = EItemType::Misc;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	EItemRarity Rarity = EItemRarity::Common;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item", meta = (ClampMin = "1"))
	int32 MaxStack = 1;

	// Stat modifier value (e.g., +15 ATK for weapons, +50 HP for potions)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float Value = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	UTexture2D* Icon = nullptr;

	// Actor class to spawn when this item is placed in the world
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	TSubclassOf<AActor> WorldMesh;

	bool IsValid() const
	{
		return !ItemID.IsNone();
	}

	bool operator==(const FItemData& Other) const
	{
		return ItemID == Other.ItemID;
	}
};

// Primary data asset for individual item definitions, integrates with AssetManager
UCLASS(BlueprintType)
class YOURPROJECT_API URPGItemAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Item")
	FItemData ItemData;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("RPGItem", GetFName());
	}
};
