// RPGSaveGame.cpp — Implementation of URPGSaveGame

#include "RPGSaveGame.h"
#include "Kismet/GameplayStatics.h"

URPGSaveGame::URPGSaveGame()
	: PlayerName(TEXT(""))
	, PlayerLevel(1)
	, CurrentHP(100.f)
	, MaxHP(100.f)
	, CurrentMana(50.f)
	, MaxMana(50.f)
	, PlayerTransform(FTransform::Identity)
	, SaveDateTime(FDateTime::Now())
	, TotalPlayTime(0.f)
{
}

bool URPGSaveGame::SaveProgress(URPGSaveGame* SaveData, const FString& SlotName, int32 UserIndex)
{
	if (!SaveData)
	{
		UE_LOG(LogTemp, Warning, TEXT("SaveProgress: SaveData is null"));
		return false;
	}

	SaveData->SaveDateTime = FDateTime::Now();

	return UGameplayStatics::SaveGameToSlot(SaveData, SlotName, UserIndex);
}

URPGSaveGame* URPGSaveGame::LoadProgress(const FString& SlotName, int32 UserIndex)
{
	if (!UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("LoadProgress: Slot '%s' does not exist"), *SlotName);
		return nullptr;
	}

	USaveGame* Loaded = UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex);
	URPGSaveGame* RPGData = Cast<URPGSaveGame>(Loaded);

	if (!RPGData)
	{
		UE_LOG(LogTemp, Error, TEXT("LoadProgress: Failed to cast slot '%s' to URPGSaveGame"), *SlotName);
	}

	return RPGData;
}
