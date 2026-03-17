// RPGHUDWidget.cpp
// Updates HUD elements (progress bars, text blocks) with current character data.

#include "RPGHUDWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void URPGHUDWidget::UpdateHP(float Current, float Max)
{
	if (HPBar && Max > 0.f)
	{
		HPBar->SetPercent(Current / Max);
	}
}

void URPGHUDWidget::UpdateStamina(float Current, float Max)
{
	if (StaminaBar && Max > 0.f)
	{
		StaminaBar->SetPercent(Current / Max);
	}
}

void URPGHUDWidget::UpdateLevel(int32 Level)
{
	if (LevelText)
	{
		LevelText->SetText(FText::FromString(FString::Printf(TEXT("Lv. %d"), Level)));
	}
}

void URPGHUDWidget::UpdateGold(int32 Gold)
{
	if (GoldText)
	{
		GoldText->SetText(FText::FromString(FString::Printf(TEXT("%d G"), Gold)));
	}
}
