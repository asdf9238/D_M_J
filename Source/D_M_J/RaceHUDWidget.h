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
    // ✅ 블루프린트에서 연결할 텍스트 변수 선언
    UPROPERTY(meta = (BindWidget))
    UTextBlock* LapsRemainingText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* CheckpointsRemainingText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* TimeLeftText;

    // ✅ UI 업데이트 함수 (C++ & 블루프린트에서 호출 가능)
    UFUNCTION(BlueprintCallable, Category = "Race HUD")
    void UpdateRaceHUD(int32 Laps, int32 Checkpoints, float Time);
};
