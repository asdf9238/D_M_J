#include "TurretHUD.h"
#include "Components/TextBlock.h"

void UTurretHUD::UpdateAmmoCount(int32 CurrentAmmo, bool bIsReloading)
{
    if (AmmoCountText)
    {
        if (bIsReloading)
        {
            AmmoCountText->SetText(FText::FromString(TEXT("장전 중...")));
        }
        else
        {
            AmmoCountText->SetText(FText::FromString(FString::Printf(TEXT("Ammo: %d"), CurrentAmmo)));
        }
    }
}

void UTurretHUD::UpdateCannonStatus(bool bCanFire)
{
    if (CannonStatusText)
    {
        if (bCanFire)
        {
            CannonStatusText->SetText(FText::FromString(TEXT("발사 가능")));
        }
        else
        {
            CannonStatusText->SetText(FText::FromString(TEXT("장전 중...")));
        }
    }
}
