#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Components/WidgetComponent.h" // UI 컴포넌트 추가
#include "ReloadWidget.h" // 우리가 만든 UI 클래스 추가
#include "JYP_Turret.generated.h"

UCLASS()
class D_M_J_API AJYP_Turret : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	AJYP_Turret();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** Components */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* BaseMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* BarrelPivot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* BarrelMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* MuzzleLocation;

	/** UI 위젯 컴포넌트 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	UWidgetComponent* ReloadWidget;

	/** UI 업데이트 함수 */
	void UpdateReloadUI();

	/** 터렛 회전 관련 함수 */
	void RotateBase(float Value);
	void RotateBarrel(float Value);

	/** 발사 관련 함수 */
	void StartFiringBullet();  // 버튼을 누를 때 호출
	void StopFiringBullet();   // 버튼을 뗄 때 호출
	void FireBullet();         // 총알 발사 (실제 발사)
	void FireCannon();         // 대포 발사 (단발 발사)

	/** 재장전 함수 */
	void ReloadBullet();
	void ReloadCannon();

protected:
	/** 터렛 회전 관련 변수 */
	UPROPERTY(EditAnywhere, Category = "Turret Settings")
	float BaseRotationSpeed = 50.0f;

	UPROPERTY(EditAnywhere, Category = "Turret Settings")
	float BarrelRotationSpeed = 30.0f;

	UPROPERTY(EditAnywhere, Category = "Turret Settings")
	float MaxBarrelRoll = 45.0f;

	UPROPERTY(EditAnywhere, Category = "Turret Settings")
	float MinBarrelRoll = -10.0f;

	/** 총알 발사 관련 변수 */
	UPROPERTY(EditAnywhere, Category = "Fire Settings", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<class ABulletProjectile> BulletProjectileClass;

	UPROPERTY(EditAnywhere, Category = "Fire Settings")
	float BulletFireRate = 0.1f; // 총알 발사 속도 (초 단위)

	UPROPERTY(EditAnywhere, Category = "Fire Settings")
	float BulletReloadTime = 3.0f;

	UPROPERTY(EditAnywhere, Category = "Fire Settings")
	int32 MaxBullets = 30;

	UPROPERTY(VisibleAnywhere, Category = "Fire State")
	int32 CurrentBullets;

	UPROPERTY(VisibleAnywhere, Category = "Fire State")
	bool bIsBulletReloading;

	/** 대포 발사 관련 변수 */
	UPROPERTY(EditAnywhere, Category = "Fire Settings", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<class ACannonProjectile> CannonProjectileClass;

	UPROPERTY(EditAnywhere, Category = "Fire Settings")
	float CannonReloadTime = 5.0f; // 대포 재장전 시간

	UPROPERTY(VisibleAnywhere, Category = "Fire State")
	bool bIsCannonReloading;

	/** 타이머 핸들 */
	FTimerHandle BulletFireTimerHandle;  // 총알 발사 타이머
	FTimerHandle BulletReloadTimerHandle;
	FTimerHandle CannonReloadTimerHandle; // 대포 재장전 타이머
};
