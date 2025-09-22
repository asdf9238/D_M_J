#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "Sound/SoundBase.h"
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

    UFUNCTION(BlueprintCallable, Category = "Camera")
    void SetupTurretCamera();


    /** ===================== 사운드 설정 ===================== */

   

    // ✅ 레이저 루프 사운드 에셋
    UPROPERTY(EditAnywhere, Category = "Sound")
    USoundBase* LaserLoopSound;

    // ✅ 루프 사운드용 오디오 컴포넌트
    UPROPERTY()
    UAudioComponent* LaserSoundComponent;

    /** ===================== 🔥 머즐 플래시 효과 추가 ===================== */

    UPROPERTY(EditAnywhere, Category = "Effects")
    UNiagaraSystem* LaserMuzzleFlashEffect;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components")
    UNiagaraComponent* LaserMuzzleEffectComponent;


    void PlayMuzzleFlash(UParticleSystem* MuzzleEffect);

    // 레이저 피격 이펙트

    UPROPERTY(EditAnywhere, Category = "Laser")
    UNiagaraSystem* LaserImpactEffect;

    //차징샷 발사 궤적 이펙트
    UPROPERTY(EditAnywhere, Category = "Charge Shot|Effects")
    UNiagaraSystem* ChargeShotTrailEffect;

    // 
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Charge Shot|Components")
    UNiagaraComponent* ChargeTrailComponent;




    /** ===================== UI 시스템 ===================== */

    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UTurretHUD> TurretHUDClass;

    UPROPERTY()
    UTurretHUD* TurretHUD;

    UFUNCTION(BlueprintCallable, Category = "HUD")
    void SetupTurretHUD();

    void UpdateLaserUI();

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

    /** ===================== 차징샷 설정 ===================== */

    // 차징에 걸리는 시간 (예: 3초)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Charge Shot")
    float ChargeTimeRequired = 1.5f;
    //데미지
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Charge Shot")
    float ChargeShotDamage = 100.0f;


    // 현재 차징된 시간 (내부 계산용)
    float CurrentChargeTime = 0.0f;

    // 차징 중 여부
    bool bIsChargingShot = false;

    // 발사 조건 충족 여부 (3초 이상 충전 완료되었는가)
    bool bIsChargeReady = false;

    // 차징 진행 타이머 핸들
    FTimerHandle ChargeShotTimerHandle;

    /** ===================== 차징샷 함수 ===================== */

    // 차징 시작 (버튼 누름)
    UFUNCTION(BlueprintCallable, Category = "Charge Shot")
    void StartChargingShot();

    // 차징 중지 (버튼 뗌)
    UFUNCTION(BlueprintCallable, Category = "Charge Shot")
    void StopChargingShot();

    // 실제 발사 처리
    void FireChargeShot();

    // 차징 시간 누적 처리 (타이머용 내부 함수)
    void UpdateChargeShotProgress();


    /** ===================== 차징샷 이펙트 ===================== */

    // 발사 순간 피격 지점에서 터지는 이펙트 (Hit된 대상 위치에서 보여짐)
    UPROPERTY(EditAnywhere, Category = "Charge Shot|Effects")
    UNiagaraSystem* ChargeShotImpactEffect;

    // 발사 순간 총구에서 나가는 이펙트 (Muzzle 위치에서 발생)
    UPROPERTY(EditAnywhere, Category = "Charge Shot|Effects")
    UNiagaraSystem* ChargeShotMuzzleEffect;

    // 차징 중일 때 총구에서 지속적으로 보여줄 이펙트 (예: 에너지 모임 느낌)
    UPROPERTY(EditAnywhere, Category = "Charge Shot|Effects")
    UNiagaraSystem* ChargeChargingLoopEffect;

    // 실제 Niagara 컴포넌트 (차징 루프용, 액터에 붙여서 활성/비활성함)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components")
    UNiagaraComponent* ChargingLoopComponent;




    /** ===================== 차징샷 사운드 ===================== */

// 발사 시 효과음
    UPROPERTY(EditAnywhere, Category = "Charge Shot|Sound")
    USoundBase* ChargeShotFireSound;

    // 기존 루프 사운드 삭제 (있어도 상관없지만 사용 안할거니까)
    UPROPERTY(EditAnywhere, Category = "Charge Shot|Sound")
    USoundBase* ChargeShotChargingSound; // ✅ 7초짜리 일회용 사운드

    UPROPERTY()
    UAudioComponent* ChargingSoundComponent; // ✅ 사운드 컨트롤용 컴포넌트



    bool bHasSetupHUD = false;

    /** ===================== 🔥 Niagara Laser System ===================== */

      // Niagara 이펙트 시스템 (에디터에서 NS_LaserBeam 지정)
    UPROPERTY(EditAnywhere, Category = "Laser")
    UNiagaraSystem* LaserBeamEffect;

    // 나이아가라 컴포넌트
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components")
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
    float LaserDrainRate = 3.0f;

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

    // 에너지 UI 최적화를 위한 내부 값
    float LastLaserUIValue = -1.0f;

    // HUD용으로 2P 컨트롤러 캐싱
    APlayerController* CachedController2P = nullptr;

    //차징샷 트레일 이펙트가 계속 남아서 꺼줄 타이머핸들
    FTimerHandle ChargeTrailDeactivateTimer;

    /** BP_GI의 DualMode 여부 리플렉션으로 가져오기 */
    bool IsDualModeActive() const;


};
