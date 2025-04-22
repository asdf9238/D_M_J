#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TurretHUD.generated.h"

UCLASS()
class D_M_J_API UTurretHUD : public UUserWidget
{
    GENERATED_BODY()

public:


    UFUNCTION(BlueprintImplementableEvent, Category = "Laser UI")
    void UpdateLaserEnergy(float CurrentEnergy, float MaxEnergy); // ✅ 선언만, 구현 X

    UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
    void UpdateChargeProgress(float CurrentTime, float MaxTime);


};