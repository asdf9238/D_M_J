#include "JYP_Turret.h"
#include "BulletProjectile.h"
#include "CannonProjectile.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "TurretHUD.h"
#include "NiagaraFunctionLibrary.h"

// 생성자: 터렛의 기본 컴포넌트 초기화
AJYP_Turret::AJYP_Turret()
{
    PrimaryActorTick.bCanEverTick = true;

    // 터렛 본체 (기본 회전 중심)
    BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
    RootComponent = BaseMesh;

    // 포신 회전 중심
    BarrelPivot = CreateDefaultSubobject<USceneComponent>(TEXT("BarrelPivot"));
    BarrelPivot->SetupAttachment(BaseMesh);

    // 포신 메쉬
    BarrelMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BarrelMesh"));
    BarrelMesh->SetupAttachment(BarrelPivot);

    // 총알 & 대포 발사 위치
    MuzzleLocation = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzleLocation"));
    MuzzleLocation->SetupAttachment(BarrelMesh);

    LaserBeamComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("LaserBeam"));
    LaserBeamComponent->SetupAttachment(MuzzleLocation); // 총구에 부착
    LaserBeamComponent->SetAutoActivate(false); // 자동 실행 X

    LaserMuzzleEffectComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("LaserMuzzleFlash"));
    LaserMuzzleEffectComponent->SetupAttachment(MuzzleLocation);
    LaserMuzzleEffectComponent->SetAutoActivate(false); // 시작 시 꺼져있게

}

void AJYP_Turret::BeginPlay()
{
    Super::BeginPlay();

    // 🔹 UI 생성 및 설정
    SetupTurretHUD();

    // 🔹 2P 컨트롤러 가져오기
    APlayerController* PlayerController2P = UGameplayStatics::GetPlayerController(this, 1);

    if (PlayerController2P && TurretHUDClass)
    {
        if (TurretHUD) // 기존 UI가 있으면 삭제
        {
            TurretHUD->RemoveFromParent();
            TurretHUD = nullptr;
        }

        TurretHUD = CreateWidget<UTurretHUD>(PlayerController2P, TurretHUDClass);
        if (TurretHUD)
        {
            TurretHUD->AddToViewport(); // 🔹 UI를 화면에 추가
            UpdateAmmoUI();
            UpdateCannonUI();
        }
    }

    // 머즐 이펙트 시스템 지정 (런타임에 설정해도 됨)
    if (LaserMuzzleFlashEffect)
    {
        LaserMuzzleEffectComponent->SetAsset(LaserMuzzleFlashEffect);
    }



  
    CurrentLaserEnergy = MaxLaserEnergy;

}

void AJYP_Turret::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 🔹 2P 컨트롤러가 아직 없고, HUD 설정이 안 되어 있다면 계속 확인
    if (!bHasSetupHUD)
    {
        APlayerController* PlayerController2P = UGameplayStatics::GetPlayerController(this, 1);

        if (PlayerController2P) // 2P 컨트롤러가 감지되었으면 HUD 설정
        {
            SetupTurretHUD();
            bHasSetupHUD = true; // 한 번만 실행되도록 설정
        }
    }
    

    
}

// 터렛 회전 (Yaw: 좌우, Pitch: 상하)
void AJYP_Turret::RotateTurret(float YawValue, float PitchValue)
{
    // 좌우(Yaw) 회전 처리
    if (FMath::Abs(YawValue) > KINDA_SMALL_NUMBER)
    {
        FRotator NewRotation = BaseMesh->GetRelativeRotation();
        NewRotation.Yaw = FMath::Clamp(NewRotation.Yaw + (YawValue * BaseRotationSpeed * GetWorld()->DeltaTimeSeconds),
            MinYawRotation, MaxYawRotation);
        BaseMesh->SetRelativeRotation(NewRotation);

        // 터렛 이동 사운드 재생
        if (TurretMoveSound)
        {
            UGameplayStatics::PlaySoundAtLocation(this, TurretMoveSound, GetActorLocation());
        }
    }

    // 상하(Pitch) 회전 처리
    if (FMath::Abs(PitchValue) > KINDA_SMALL_NUMBER)
    {
        FRotator NewRotation = BarrelPivot->GetRelativeRotation();
        NewRotation.Roll = FMath::Clamp(NewRotation.Roll + (PitchValue * BarrelRotationSpeed * GetWorld()->DeltaTimeSeconds),
            MinBarrelPitch, MaxBarrelPitch);
        BarrelPivot->SetRelativeRotation(NewRotation);
    }
}

//총구 화염 이펙트 위치 가져오기
void AJYP_Turret::PlayMuzzleFlash(UParticleSystem* MuzzleEffect)
{
    if (MuzzleEffect && MuzzleLocation)
    {
        FVector MuzzleFlashLocation = MuzzleLocation->GetComponentLocation();
        UGameplayStatics::SpawnEmitterAttached(MuzzleEffect, MuzzleLocation, NAME_None, FVector::ZeroVector, FRotator::ZeroRotator, EAttachLocation::SnapToTarget);
    }
}

void AJYP_Turret::SetupTurretCamera()
{
    APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 1);
    if (!PlayerController) return;

    // 🔹 2P 카메라를 터렛 카메라로 설정
    PlayerController->SetViewTargetWithBlend(this, 0.0f);
}


//발사체 속도에 차량 속도 더하기
FVector AJYP_Turret::GetVehicleVelocity()
{
    AActor* OwnerVehicle = GetOwner();
    if (OwnerVehicle)
    {
        return OwnerVehicle->GetVelocity();
    }
    return FVector::ZeroVector;
}

// 🔥 레이저 발사 시작
void AJYP_Turret::StartLaserBeam()
{
    if (bIsFiringLaser || !LaserBeamEffect || CurrentLaserEnergy <= 0.0f)
        return;

    bIsFiringLaser = true;

    // 메인 레이저 빔 시작
    LaserBeamComponent->SetAsset(LaserBeamEffect);
    LaserBeamComponent->Activate(true);

    // ✅ 머즐 플래시 시작
    if (LaserMuzzleEffectComponent && LaserMuzzleFlashEffect)
    {
        LaserMuzzleEffectComponent->Activate(true);
    }

    GetWorld()->GetTimerManager().SetTimer(
        LaserUpdateTimer,
        this,
        &AJYP_Turret::UpdateLaserBeam,
        0.01f,
        true
    );

    if (bIsLaserRecharging)
    {
        GetWorld()->GetTimerManager().ClearTimer(LaserRechargeTimer);
        bIsLaserRecharging = false;
    }
}

// 🔄 레이저 위치 업데이트 + 에너지 소모
void AJYP_Turret::UpdateLaserBeam()
{
    if (!bIsFiringLaser || !LaserBeamComponent)
        return;

    CurrentLaserEnergy -= LaserDrainRate * 0.01f;
    if (CurrentLaserEnergy <= 0.0f)
    {
        CurrentLaserEnergy = 0.0f;
        StopLaserBeam();
        return;
    }

    FVector StartLocation = MuzzleLocation->GetComponentLocation();
    FVector ForwardVector = MuzzleLocation->GetForwardVector();
    FVector EndLocation = StartLocation + (ForwardVector * LaserMaxRange);

    FHitResult HitResult;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    bool bHit = GetWorld()->LineTraceSingleByChannel(
        HitResult,
        StartLocation,
        EndLocation,
        ECC_Visibility,
        Params
    );

    FVector BeamWorldEnd = bHit ? HitResult.ImpactPoint : EndLocation;
    FVector BeamLocalEnd = MuzzleLocation->GetComponentTransform().InverseTransformPosition(BeamWorldEnd);

    LaserBeamComponent->SetWorldLocation(StartLocation);
    LaserBeamComponent->SetVectorParameter(TEXT("BeamEnd"), BeamLocalEnd);

    if (bHit && HitResult.GetActor())
    {
        UGameplayStatics::ApplyDamage(
            HitResult.GetActor(),
            0.5f, // 데미지 수치 조절 가능
            GetInstigatorController(), // 공격자 (보통 플레이어)
            this, // 데미지 유발자
            UDamageType::StaticClass()
        );
    }


    // ✅ 피격 이펙트 생성
    if (bHit && LaserImpactEffect)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            GetWorld(),
            LaserImpactEffect,
            HitResult.ImpactPoint,
            HitResult.ImpactNormal.Rotation()
        );
    }
}



// 🛑 레이저 발사 중지
void AJYP_Turret::StopLaserBeam()
{
    if (!bIsFiringLaser)
        return;

    bIsFiringLaser = false;

    if (LaserBeamComponent)
    {
        LaserBeamComponent->DeactivateImmediate();
    }

    if (LaserMuzzleEffectComponent)
    {
        LaserMuzzleEffectComponent->DeactivateImmediate();
    }

    // 💥 반드시 타이머 정리
    GetWorld()->GetTimerManager().ClearTimer(LaserUpdateTimer);

    if (!bIsLaserRecharging)
    {
        bIsLaserRecharging = true;

        GetWorld()->GetTimerManager().SetTimer(
            LaserRechargeTimer,
            this,
            &AJYP_Turret::RechargeLaser,
            0.1f,
            true
        );
    }
}


// 🔋 에너지 충전
void AJYP_Turret::RechargeLaser()
{
    if (bIsFiringLaser)
    {
        GetWorld()->GetTimerManager().ClearTimer(LaserRechargeTimer);
        bIsLaserRecharging = false;
        return;
    }

    CurrentLaserEnergy += LaserRechargeRate * 0.1f;
    if (CurrentLaserEnergy >= MaxLaserEnergy)
    {
        CurrentLaserEnergy = MaxLaserEnergy;
        GetWorld()->GetTimerManager().ClearTimer(LaserRechargeTimer);
        bIsLaserRecharging = false;
    }
}


// 총알 발사 (자동 발사 가능)
void AJYP_Turret::FireBullet()
{
    if (bIsBulletReloading || CurrentBullets <= 0 || !BulletProjectileClass)
    {
        StopFiringBullet();  // 총알이 없거나 장전 중이면 발사 중지
        return;
    }
    // 🚀 2P 컨트롤러 가져오기
    APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 1);
    if (!PlayerController) return;

    // 🔹 카메라 위치 & 회전값 가져오기
    FVector CameraLocation;
    FRotator CameraRotation;
    PlayerController->GetPlayerViewPoint(CameraLocation, CameraRotation);

    // 🔥 카메라 조준선 (Line Trace)
    FVector TraceStart = CameraLocation;
    FVector TraceEnd = TraceStart + (CameraRotation.Vector() * 10000.0f);

    FHitResult HitResult;
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(this);

    FVector TargetLocation = TraceEnd;
    if (GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECC_Visibility, QueryParams))
    {
        TargetLocation = HitResult.ImpactPoint;
    }

    // 🔹 총구 위치에서 조준선 방향으로 총알 발사
    FVector MuzzlePosition = MuzzleLocation->GetComponentLocation();
    FVector FireDirection = (TargetLocation - MuzzlePosition).GetSafeNormal();

    // 🔥 총알 생성
    FRotator FireRotation = FireDirection.Rotation();
    ABulletProjectile* Bullet = GetWorld()->SpawnActor<ABulletProjectile>(BulletProjectileClass, MuzzlePosition, FireRotation);

    if (Bullet && Bullet->ProjectileMovement)
    {
        FVector VehicleVelocity = GetVehicleVelocity();
        Bullet->ProjectileMovement->Velocity = FireDirection * Bullet->ProjectileMovement->InitialSpeed + VehicleVelocity;
    }


    PlayMuzzleFlash(BulletMuzzleFlashEffect);

    // UI가 없으면 생성 (컷씬 이후 처음 발사 시)
    if (!TurretHUD)
    {
        SetupTurretHUD();
    }
    // 총알 발사 사운드 재생
    if (BulletFireSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, BulletFireSound, GetActorLocation());
    }

    // 총알 개수 감소 및 상태 체크
    CurrentBullets--;
    UE_LOG(LogTemp, Log, TEXT("총알 발사! 남은 총알: %d"), CurrentBullets);

    // 🔹 UI 업데이트 (현재 탄약 개수 반영)
    UpdateAmmoUI();

    // 총알이 모두 소진되면 장전 시작
    if (CurrentBullets <= 0)
    {
        bIsBulletReloading = true;

        //  장전 시작 소리 재생
        if (BulletReloadSound)
        {
            UGameplayStatics::PlaySoundAtLocation(this, BulletReloadSound, GetActorLocation());
        }

        
        UE_LOG(LogTemp, Warning, TEXT("총알 장전 시작 (%.1f초)"), BulletReloadTime);
        GetWorld()->GetTimerManager().SetTimer(BulletReloadTimerHandle, this, &AJYP_Turret::ReloadBullet, BulletReloadTime, false);

        // 🔹 UI 업데이트 (장전 중으로 변경)
        UpdateAmmoUI();

    }
}

// 자동 발사 시작 (버튼 누름)
void AJYP_Turret::StartFiringBullet()
{
    if (bIsFiringBullet || bIsBulletReloading || CurrentBullets <= 0 || !BulletProjectileClass)
    {
        return;
    }

    bIsFiringBullet = true;

    // 첫 번째 발사 실행
    FireBullet();

    // 일정 간격으로 자동 발사
    GetWorld()->GetTimerManager().SetTimer(BulletFireTimerHandle, this, &AJYP_Turret::FireBullet, BulletFireRate, true);
}

// 자동 발사 중지 (버튼 뗌)
void AJYP_Turret::StopFiringBullet()
{
    bIsFiringBullet = false;
    GetWorld()->GetTimerManager().ClearTimer(BulletFireTimerHandle);
}

// 총알 장전 완료
void AJYP_Turret::ReloadBullet()
{
    bIsBulletReloading = false;
    CurrentBullets = 40;
    UE_LOG(LogTemp, Log, TEXT("총알 장전 완료! 현재 총알: %d"), CurrentBullets);
    
    // 🔹 UI 업데이트 (장전 완료 후 탄약 표시)
    UpdateAmmoUI();

}

// 대포 발사 (단발)
void AJYP_Turret::FireCannon()
{
    if (bIsCannonReloading || !CannonProjectileClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("대포 발사 불가 (장전 중)"));
        return;
    }

    // 🚀 2P 컨트롤러 가져오기
    APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 1);
    if (!PlayerController) return;

    // 🔹 카메라 위치 & 회전값 가져오기
    FVector CameraLocation;
    FRotator CameraRotation;
    PlayerController->GetPlayerViewPoint(CameraLocation, CameraRotation);

    // 🔥 카메라 조준선 (Line Trace)
    FVector TraceStart = CameraLocation;
    FVector TraceEnd = TraceStart + (CameraRotation.Vector() * 10000.0f);

    FHitResult HitResult;
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(this);

    FVector TargetLocation = TraceEnd;
    if (GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECC_Visibility, QueryParams))
    {
        TargetLocation = HitResult.ImpactPoint;
    }

    // 🔹 총구 위치에서 조준선 방향으로 대포 발사
    FVector MuzzlePosition = MuzzleLocation->GetComponentLocation();
    FVector FireDirection = (TargetLocation - MuzzlePosition).GetSafeNormal();

    // 🔥 대포탄 생성
    FRotator FireRotation = FireDirection.Rotation();
    ACannonProjectile* Cannon = GetWorld()->SpawnActor<ACannonProjectile>(CannonProjectileClass, MuzzlePosition, FireRotation);

    if (Cannon && Cannon->ProjectileMovement)
    {
        FVector VehicleVelocity = GetVehicleVelocity();
        Cannon->ProjectileMovement->Velocity = FireDirection * Cannon->ProjectileMovement->InitialSpeed + VehicleVelocity;
    }

    PlayMuzzleFlash(CannonMuzzleFlashEffect);


    // 대포 발사 사운드 재생
    if (CannonFireSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, CannonFireSound, GetActorLocation());
    }

    // 대포 장전 시작
    bIsCannonReloading = true;


    //장전 시작 소리 재생
    if (CannonReloadSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, CannonReloadSound, GetActorLocation());
    }

    UE_LOG(LogTemp, Warning, TEXT("대포 장전 시작 (%.1f초)"), CannonReloadTime);
    GetWorld()->GetTimerManager().SetTimer(CannonReloadTimerHandle, this, &AJYP_Turret::ReloadCannon, CannonReloadTime, false);

    // 🔹 캐논 UI 업데이트 (발사 후 장전 상태로 변경)
    UpdateCannonUI();
}

// 대포 장전 완료
void AJYP_Turret::ReloadCannon()
{
    bIsCannonReloading = false;
    UE_LOG(LogTemp, Log, TEXT("대포 장전 완료"));

    // 🔹 캐논 UI 업데이트 (장전 완료 후 "발사 가능" 표시)
    UpdateCannonUI();
}

// 🔹 탄약 UI 업데이트
void AJYP_Turret::UpdateAmmoUI()
{
    if (TurretHUD)
    {
        UE_LOG(LogTemp, Warning, TEXT("🔫 UI 업데이트 실행 | 남은 탄약: %d | 장전 중: %s"),
            CurrentBullets, bIsBulletReloading ? TEXT("True") : TEXT("False"));

        TurretHUD->UpdateAmmoCount(CurrentBullets, bIsBulletReloading);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("🚨 UpdateAmmoUI: TurretHUD가 NULL입니다! UI 업데이트 실패."));
    }
}

// 🔹 캐논 UI 업데이트
void AJYP_Turret::UpdateCannonUI()
{
    if (TurretHUD)
    {
        UE_LOG(LogTemp, Warning, TEXT("🔫 캐논 UI 업데이트 실행 | 장전 중: %s"),
            bIsCannonReloading ? TEXT("True") : TEXT("False"));

        TurretHUD->UpdateCannonStatus(!bIsCannonReloading);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("🚨 UpdateCannonUI: TurretHUD가 NULL입니다! UI 업데이트 실패."));
    }
}

void AJYP_Turret::SetupTurretHUD()
{
    if (bHasSetupHUD) return; // 이미 실행되었으면 중복 실행 방지

    APlayerController* PlayerController2P = UGameplayStatics::GetPlayerController(this, 1);
    if (!PlayerController2P)
    {
        UE_LOG(LogTemp, Error, TEXT("🚨 2P 컨트롤러를 찾을 수 없습니다!"));
        return;
    }

    if (!TurretHUDClass)
    {
        UE_LOG(LogTemp, Error, TEXT("🚨 TurretHUDClass가 설정되지 않았습니다! UI 생성 불가."));
        return;
    }

    // 🔹 기존 UI 제거 (중복 생성 방지)
    if (TurretHUD)
    {
        TurretHUD->RemoveFromParent();
        TurretHUD = nullptr;
    }

    // 🔹 UI 생성
    TurretHUD = CreateWidget<UTurretHUD>(PlayerController2P, TurretHUDClass);

    if (!TurretHUD)
    {
        UE_LOG(LogTemp, Error, TEXT("🚨 TurretHUD 위젯 생성 실패!"));
        return;
    }

    // 🔹 UI를 2P 화면에 추가
    TurretHUD->AddToPlayerScreen(0);

    UE_LOG(LogTemp, Warning, TEXT("✅ TurretHUD 위젯 생성 성공!"));

    // 🔹 UI 업데이트 (탄약 & 캐논 상태)
    UpdateAmmoUI();
    UpdateCannonUI();

    bHasSetupHUD = true; // HUD 설정 완료
}