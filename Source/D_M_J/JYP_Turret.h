#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "JYP_Turret.generated.h"

UCLASS()
class D_M_J_API AJYP_Turret : public AActor
{
    GENERATED_BODY()

public:
    // 생성자
    AJYP_Turret();

protected:
    // 게임 시작 시 호출
    virtual void BeginPlay() override;

public:
    // 매 프레임 호출
    virtual void Tick(float DeltaTime) override;

    /** ===================== 터렛 컴포넌트 ===================== */

    // 터렛 본체
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* BaseMesh;

    // 포신 회전 중심
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USceneComponent* BarrelPivot;

    // 포신
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* BarrelMesh;

    // 총알 발사 위치
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USceneComponent* MuzzleLocation;

    /** ===================== 블루프린트에서 호출할 함수 ===================== */

    // 터렛 회전 (차량에서 호출)
    UFUNCTION(BlueprintCallable, Category = "Turret Control")
    void RotateTurret(float YawValue, float PitchValue);

    // 총알 발사 (차량에서 호출)
    UFUNCTION(BlueprintCallable, Category = "Fire Control")
    void FireBullet();

    // 대포 발사 (차량에서 호출)
    UFUNCTION(BlueprintCallable, Category = "Fire Control")
    void FireCannon();

protected:
    /** 터렛 회전 속도 */
    UPROPERTY(EditAnywhere, Category = "Turret Settings")
    float BaseRotationSpeed = 50.0f;

    UPROPERTY(EditAnywhere, Category = "Turret Settings")
    float BarrelRotationSpeed = 30.0f;

    UPROPERTY(EditAnywhere, Category = "Turret Settings")
    float MaxBarrelPitch = 45.0f; // 포신 최대 각도

    UPROPERTY(EditAnywhere, Category = "Turret Settings")
    float MinBarrelPitch = -10.0f; // 포신 최소 각도

    /** 총알 및 대포 발사 설정 */
    UPROPERTY(EditAnywhere, Category = "Fire Settings")
    TSubclassOf<class ABulletProjectile> BulletProjectileClass;

    UPROPERTY(EditAnywhere, Category = "Fire Settings")
    TSubclassOf<class ACannonProjectile> CannonProjectileClass;
};


