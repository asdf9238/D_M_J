#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "RaceHUDWidget.generated.h"

UCLASS()
class D_M_J_API URaceHUDWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    // 하나씩 표시할 텍스트 위젯들
    UPROPERTY(meta = (BindWidget))
    UTextBlock* LapsRemainingText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* CheckpointsRemainingText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* TimeLeftText;

    // 전체 정보 업데이트용 함수
    UFUNCTION(BlueprintCallable, Category = "Race HUD")
    void UpdateRaceHUD(int32 CurrentLap, int32 MaxLaps, int32 CurrentCheckpointIndex, int32 TotalCheckpoints, float Time);
};
