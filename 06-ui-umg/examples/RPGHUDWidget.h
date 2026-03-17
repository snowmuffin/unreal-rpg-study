// RPGHUDWidget.h
// UUserWidget subclass for the RPG HUD displaying HP, Stamina, Level, and Gold.
// Uses BindWidget to link C++ variables with Widget Blueprint counterparts.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RPGHUDWidget.generated.h"

class UProgressBar;
class UTextBlock;

UCLASS()
class YOURPROJECT_API URPGHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// ── Bound Widgets (must match names in Widget Blueprint) ──

	UPROPERTY(meta = (BindWidget))
	UProgressBar* HPBar;

	UPROPERTY(meta = (BindWidget))
	UProgressBar* StaminaBar;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* LevelText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* GoldText;

	// ── Update Functions ──

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateHP(float Current, float Max);

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateStamina(float Current, float Max);

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateLevel(int32 Level);

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateGold(int32 Gold);
};
