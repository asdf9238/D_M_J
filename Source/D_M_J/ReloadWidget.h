#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ReloadWidget.generated.h"

UCLASS()
class D_M_J_API UReloadWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// UI 업데이트 함수 (C++에서 호출)
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateUI(int32 CurrentBullets, bool bIsBulletReloading, bool bIsCannonReloading);

protected:
	// 블루프린트에서 연결할 UI 텍스트
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* Text_GunAmmo;

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* Text_CannonStatus;
};
