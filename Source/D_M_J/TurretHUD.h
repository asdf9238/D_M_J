#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TurretHUD.generated.h"

UCLASS()
class D_M_J_API UTurretHUD : public UUserWidget
{
    GENERATED_BODY()

public:
    // 🔹 탄약 수 업데이트 함수
    UFUNCTION(BlueprintCallable, Category = "HUD")
    void UpdateAmmoCount(int32 CurrentAmmo, bool bIsReloading);

    // 🔹 캐논 발사 상태 업데이트 함수
    UFUNCTION(BlueprintCallable, Category = "HUD")
    void UpdateCannonStatus(bool bCanFire);

protected:
    // 🔹 현재 남은 탄약 수 표시 UI
    UPROPERTY(meta = (BindWidget))
    class UTextBlock* AmmoCountText;

    // 🔹 캐논 발사 가능 여부 표시 UI
    UPROPERTY(meta = (BindWidget))
    class UTextBlock* CannonStatusText;
};
