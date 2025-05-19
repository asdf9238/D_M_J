#include "RaceHUDWidget.h"

void URaceHUDWidget::UpdateRaceHUD(int32 CurrentLap, int32 MaxLaps, int32 CurrentCheckpointIndex, int32 TotalCheckpoints, float Time)
{
    if (LapsRemainingText)
    {
        LapsRemainingText->SetText(FText::FromString(FString::Printf(TEXT("%d/%d Laps"), CurrentLap, MaxLaps)));
    }

    if (CheckpointsRemainingText)
    {
        CheckpointsRemainingText->SetText(FText::FromString(FString::Printf(TEXT("%d/%d Checkpoints"), CurrentCheckpointIndex, TotalCheckpoints)));
    }

    if (TimeLeftText)
    {
        if (Time > 0.0f)
        {
            int32 TotalSeconds = FMath::Max(0, FMath::FloorToInt(Time));
            int32 Minutes = TotalSeconds / 60;
            int32 Seconds = TotalSeconds % 60;

            FString TimeStr = FString::Printf(TEXT("%02d:%02d Time"), Minutes, Seconds);
            TimeLeftText->SetText(FText::FromString(TimeStr));
        }
        else
        {
            TimeLeftText->SetText(FText::FromString(TEXT("--:-- Time"))); // ✅ 플레이스홀더
        }
    }

}
