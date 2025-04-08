#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "Sound/SoundBase.h"
#include "TurretHUD.h"

class ABulletProjectile; // 🔹 총알 발사체 미리 선언
class ACannonProjectile; // 🔹 캐논 발사체 미리 선언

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

    UFUNCTION(BlueprintCallable, Category = "Camera")
    void SetupTurretCamera();


    /** ===================== 사운드 설정 ===================== */

    UPROPERTY(EditAnywhere, Category = "Sound")
    USoundBase* BulletFireSound;

    UPROPERTY(EditAnywhere, Category = "Sound")
    USoundBase* CannonFireSound;

    UPROPERTY(EditAnywhere, Category = "Sound")
    USoundBase* TurretMoveSound;

    UPROPERTY(EditAnywhere, Category = "Sound")
    USoundBase* BulletReloadSound;

    UPROPERTY(EditAnywhere, Category = "Sound")
    USoundBase* CannonReloadSound;

    /** ===================== 🔥 머즐 플래시 효과 추가 ===================== */
    UPROPERTY(EditAnywhere, Category = "Effects")
    UParticleSystem* BulletMuzzleFlashEffect;

    UPROPERTY(EditAnywhere, Category = "Effects")
    UParticleSystem* CannonMuzzleFlashEffect;

    UPROPERTY(EditAnywhere, Category = "Effects")
    UNiagaraSystem* LaserMuzzleFlashEffect;

    UPROPERTY()
    UNiagaraComponent* LaserMuzzleEffectComponent;

    void PlayMuzzleFlash(UParticleSystem* MuzzleEffect);

    // 레이저 피격 이펙트

    UPROPERTY(EditAnywhere, Category = "Laser")
    UNiagaraSystem* LaserImpactEffect;


    /** ===================== UI 시스템 ===================== */

    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UTurretHUD> TurretHUDClass;

    UPROPERTY()
    UTurretHUD* TurretHUD;

    UFUNCTION(BlueprintCallable, Category = "HUD")
    void SetupTurretHUD();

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

    FVector GetVehicleVelocity(); // 차량 속도 가져오기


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

    bool bHasSetupHUD = false;




    /** ===================== 🔥 Niagara Laser System ===================== */

      // Niagara 이펙트 시스템 (에디터에서 NS_LaserBeam 지정)
    UPROPERTY(EditAnywhere, Category = "Laser")
    UNiagaraSystem* LaserBeamEffect;

    // 나이아가라 컴포넌트
    UPROPERTY()
    UNiagaraComponent* LaserBeamComponent;

    // 최대 사거리
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser")
    float LaserMaxRange = 5000.0f;

    // 에너지 시스템
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser")
    float MaxLaserEnergy = 20.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Laser")
    float CurrentLaserEnergy;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser")
    float LaserDrainRate = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Laser")
    float LaserRechargeRate = 2.5f;

    bool bIsFiringLaser = false;
    bool bIsLaserRecharging = false;

    FTimerHandle LaserUpdateTimer;
    FTimerHandle LaserRechargeTimer;

    // Laser 제어 함수
    UFUNCTION(BlueprintCallable, Category = "Laser")
    void StartLaserBeam();

    UFUNCTION(BlueprintCallable, Category = "Laser")
    void StopLaserBeam();

    void UpdateLaserBeam();
    void RechargeLaser();
};
