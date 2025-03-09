#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Sound/SoundBase.h" // 사운드 관련 헤더 추가
#include "TurretHUD.h"
#include "JYP_Turret.generated.h"

UCLASS()
class D_M_J_API AJYP_Turret : public AActor
{
    GENERATED_BODY()

public:
    AJYP_Turret();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    /** ===================== 터렛 컴포넌트 ===================== */

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* BaseMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USceneComponent* BarrelPivot;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* BarrelMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USceneComponent* MuzzleLocation;

    /** ===================== 사운드 설정 ===================== */

    UPROPERTY(EditAnywhere, Category = "Sound")
    USoundBase* BulletFireSound;

    UPROPERTY(EditAnywhere, Category = "Sound")
    USoundBase* CannonFireSound;

    UPROPERTY(EditAnywhere, Category = "Sound")
    USoundBase* TurretMoveSound;

    UPROPERTY(EditAnywhere, Category = "Sound")
    USoundBase* BulletReloadSound;  // 기관총 장전 소리

    UPROPERTY(EditAnywhere, Category = "Sound")
    USoundBase* CannonReloadSound;  // 캐논 장전 소리


    /** ===================== UI 시스템 ===================== */

    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UTurretHUD> TurretHUDClass; // 🔹 블루프린트 UI 연결용

    UPROPERTY()
    UTurretHUD* TurretHUD; // 🔹 UI 인스턴스

    /** ===================== UI 업데이트 함수 ===================== */

    void UpdateAmmoUI();
    void UpdateCannonUI();

    /** ===================== 터렛 회전 설정 ===================== */

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Settings")
    float BaseRotationSpeed = 50.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Settings")
    float BarrelRotationSpeed = 30.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Settings")
    float MinYawRotation = -90.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Settings")
    float MaxYawRotation = 90.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Settings")
    float MinBarrelPitch = -10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Turret Settings")
    float MaxBarrelPitch = 45.0f;

    /** ===================== 블루프린트에서 호출할 함수 ===================== */

    UFUNCTION(BlueprintCallable, Category = "Turret Control")
    void RotateTurret(float YawValue, float PitchValue);

    UFUNCTION(BlueprintCallable, Category = "Fire Control")
    void FireBullet();

    UFUNCTION(BlueprintCallable, Category = "Fire Control")
    void FireCannon();

    /** ===================== 발사체 설정 ===================== */

    UPROPERTY(EditAnywhere, Category = "Fire Settings")
    TSubclassOf<class ABulletProjectile> BulletProjectileClass;

    UPROPERTY(EditAnywhere, Category = "Fire Settings")
    TSubclassOf<class ACannonProjectile> CannonProjectileClass;

    /** ===================== 발사 관련 변수 및 함수 ===================== */

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fire Settings")
    float BulletFireRate = 0.2f;

    bool bIsFiringBullet = false;

    FTimerHandle BulletFireTimerHandle;

    UFUNCTION(BlueprintCallable, Category = "Fire Control")
    void StartFiringBullet();

    UFUNCTION(BlueprintCallable, Category = "Fire Control")
    void StopFiringBullet();

    /** ===================== 장전 관련 변수 및 함수 ===================== */

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ammo")
    int32 CurrentBullets = 40;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Ammo")
    bool bIsCannonReloading;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ammo")
    bool bIsBulletReloading;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reload")
    float BulletReloadTime = 5.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reload")
    float CannonReloadTime = 3.0f;

    FTimerHandle BulletReloadTimerHandle;
    FTimerHandle CannonReloadTimerHandle;

    UFUNCTION(BlueprintCallable, Category = "Reload")
    void ReloadBullet();

    UFUNCTION(BlueprintCallable, Category = "Reload")
    void ReloadCannon();
};
