#include "ReloadWidget.h"
#include "Components/TextBlock.h"

void UReloadWidget::UpdateUI(int32 CurrentBullets, bool bIsBulletReloading, bool bIsCannonReloading)
{
	// 머신건 탄약 상태 업데이트
	if (Text_GunAmmo)
	{
		FString GunAmmoText = bIsBulletReloading ? "MachineGun: Reloading..." : FString::Printf(TEXT("MachineGun: %d/30"), CurrentBullets);
		Text_GunAmmo->SetText(FText::FromString(GunAmmoText));
	}

	// 캐논 상태 업데이트
	if (Text_CannonStatus)
	{
		FString CannonText = bIsCannonReloading ? "Cannon: Reloading..." : "Cannon: Ready";
		Text_CannonStatus->SetText(FText::FromString(CannonText));
	}
}
