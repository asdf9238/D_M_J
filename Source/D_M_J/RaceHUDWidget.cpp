#include "RaceHUDWidget.h"

void URaceHUDWidget::UpdateRaceHUD(int32 Laps, int32 Checkpoints, float Time)
{
    if (LapsRemainingText)
    {
        LapsRemainingText->SetText(FText::FromString(FString::Printf(TEXT("Laps Remaining: %d"), Laps)));
    }

    if (CheckpointsRemainingText)
    {
        CheckpointsRemainingText->SetText(FText::FromString(FString::Printf(TEXT("Checkpoints Remaining: %d"), Checkpoints)));
    }

    if (TimeLeftText)
    {
        TimeLeftText->SetText(FText::FromString(FString::Printf(TEXT("Time Left: %.1f"), Time)));
    }
}
