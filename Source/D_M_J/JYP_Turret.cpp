#include "JYP_Turret.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "Components/AudioComponent.h"
#include "DrawDebugHelpers.h"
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

    // ✅ 레이저 루프 사운드 컴포넌트 생성
    LaserSoundComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("LaserSoundComponent"));
    LaserSoundComponent->SetupAttachment(MuzzleLocation); // 총구에 붙이기
    LaserSoundComponent->bAutoActivate = false;

    // 차징 이펙트 컴포넌트
    ChargingLoopComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("ChargingLoopEffect"));
    ChargingLoopComponent->SetupAttachment(MuzzleLocation);
    ChargingLoopComponent->SetAutoActivate(false);

    //차징 트레일 이펙트 컴포넌트
    ChargeTrailComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("ChargeTrailComponent"));
    ChargeTrailComponent->SetupAttachment(MuzzleLocation);
    ChargeTrailComponent->SetAutoActivate(false);

    // 차징 사운드 컴포넌트
    ChargingSoundComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("ChargingSoundComponent"));
    ChargingSoundComponent->SetupAttachment(MuzzleLocation);
    ChargingSoundComponent->bAutoActivate = false;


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
          
        }
    }


  
    CurrentLaserEnergy = MaxLaserEnergy;

    // ✅ 루프 사운드 에셋 연결
    if (LaserLoopSound && LaserSoundComponent)
    {
        LaserSoundComponent->SetSound(LaserLoopSound);
    }


}

void AJYP_Turret::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 🔹 2P 컨트롤러가 아직 없고, HUD 설정이 안 되어 있다면 계속 확인
    if (!bHasSetupHUD)
    {
        // ✅ 2P 컨트롤러를 한 번만 가져와서 저장
        CachedController2P = UGameplayStatics::GetPlayerController(this, 1);

        if (CachedController2P)
        {
            SetupTurretHUD();
            bHasSetupHUD = true;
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



// 🔥 레이저 발사 시작
void AJYP_Turret::StartLaserBeam()
{
    if (bIsFiringLaser || !LaserBeamEffect || CurrentLaserEnergy <= 0.0f)
        return;

    bIsFiringLaser = true;

    // ✅ 레이저 루프 사운드 재생
    if (LaserSoundComponent && !LaserSoundComponent->IsPlaying())
    {
        LaserSoundComponent->Play();
    }


    // 메인 레이저 빔 시작
   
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
        0.1f,
        true
    );

    if (bIsLaserRecharging)
    {
        GetWorld()->GetTimerManager().ClearTimer(LaserRechargeTimer);
        bIsLaserRecharging = false;
    }
}

void AJYP_Turret::UpdateLaserUI()
{
    if (TurretHUD)
    {
        TurretHUD->UpdateLaserEnergy(CurrentLaserEnergy, MaxLaserEnergy);
    }
}

void AJYP_Turret::UpdateLaserBeam()
{
    if (!bIsFiringLaser || !LaserBeamComponent)
        return;

    float Interval = GetWorld()->DeltaTimeSeconds;
    CurrentLaserEnergy -= LaserDrainRate * Interval;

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
        AActor* HitActor = HitResult.GetActor();

        // 🚫 "PlayerVehicle" 태그를 가진 액터는 데미지 제외
        if (!HitActor->ActorHasTag("player"))
        {
            UGameplayStatics::ApplyDamage(
                HitActor,
                5.0f,
                GetInstigatorController(),
                this,
                UDamageType::StaticClass()
            );
        }
    }


    if (bHit && LaserImpactEffect)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            GetWorld(),
            LaserImpactEffect,
            HitResult.ImpactPoint,
            HitResult.ImpactNormal.Rotation()
        );
    }

    // ✅ 수정된 부분: 에너지가 변경됐을 때만 UI 갱신
    if (!FMath::IsNearlyEqual(CurrentLaserEnergy, LastLaserUIValue, 0.01f))
    {
        UpdateLaserUI();
        LastLaserUIValue = CurrentLaserEnergy;
    }
}




// 🛑 레이저 발사 중지
void AJYP_Turret::StopLaserBeam()
{
    if (!bIsFiringLaser)
        return;

    bIsFiringLaser = false;

    // ✅ 루프 사운드 중지
    if (LaserSoundComponent && LaserSoundComponent->IsPlaying())
    {
        LaserSoundComponent->Stop();
    }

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

    // ✅ 값이 변한 경우에만 UI 업데이트
    if (!FMath::IsNearlyEqual(CurrentLaserEnergy, LastLaserUIValue, 0.01f))
    {
        UpdateLaserUI();
        LastLaserUIValue = CurrentLaserEnergy;
    }
}

void AJYP_Turret::StartChargingShot()
{
    if (bIsChargingShot)
        return;

    bIsChargingShot = true;
    CurrentChargeTime = 0.0f;
    bIsChargeReady = false;

    // ✅ 차징 이펙트
    if (ChargingLoopComponent && ChargeChargingLoopEffect)
    {
        
        ChargingLoopComponent->Activate(true);
    }

    // ✅ 일회용 사운드 재생 (루프 아님)
    if (ChargingSoundComponent && ChargeShotChargingSound)
    {
        ChargingSoundComponent->SetSound(ChargeShotChargingSound);
        ChargingSoundComponent->Play();
    }

    // ✅ 타이머 시작
    GetWorld()->GetTimerManager().SetTimer(
        ChargeShotTimerHandle,
        this,
        &AJYP_Turret::UpdateChargeShotProgress,
        0.1f,
        true
    );
}


// 차징 시간 누적용 내부 함수. 타이머에 의해 반복 호출됨
void AJYP_Turret::UpdateChargeShotProgress()
{
    CurrentChargeTime += 0.1f;



    // 3초 이상 충전되면 발사 조건을 만족시킴
    if (CurrentChargeTime >= ChargeTimeRequired)
    {
        bIsChargeReady = true;
    }

    if (TurretHUD)
    {
        UE_LOG(LogTemp, Warning, TEXT("📤 UpdateChargeProgress() 호출 중... %f / %f"), CurrentChargeTime, ChargeTimeRequired);
        TurretHUD->UpdateChargeProgress(CurrentChargeTime, ChargeTimeRequired);
    }

   


}



void AJYP_Turret::StopChargingShot()
{
    if (!bIsChargingShot)
        return;

    bIsChargingShot = false;

    // ✅ 타이머 중지
    GetWorld()->GetTimerManager().ClearTimer(ChargeShotTimerHandle);

    // ✅ 이펙트 끄기
    if (ChargingLoopComponent)
    {
        ChargingLoopComponent->DeactivateImmediate();
    }

    // ✅ 사운드 강제 중단
    if (ChargingSoundComponent && ChargingSoundComponent->IsPlaying())
    {
        ChargingSoundComponent->Stop();
    }

    // ✅ HUD 초기화
    if (TurretHUD)
    {
        TurretHUD->UpdateChargeProgress(0.0f, ChargeTimeRequired);
    }

    // ✅ 발사
    if (bIsChargeReady)
    {
        FireChargeShot();
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("차징 실패: 충전 시간이 부족합니다."));
    }

    CurrentChargeTime = 0.0f;
    bIsChargeReady = false;
}





// 차징샷 발사 처리 함수
void AJYP_Turret::FireChargeShot()
{
    APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 1);
    if (!PlayerController || !MuzzleLocation)
        return;

    // 🔹 카메라 기준 라인트레이스 방향 계산
    FVector CameraLocation;
    FRotator CameraRotation;
    PlayerController->GetPlayerViewPoint(CameraLocation, CameraRotation);

    FVector TraceStart = CameraLocation;
    FVector TraceEnd = TraceStart + (CameraRotation.Vector() * 10000.0f); // 최대 사거리

    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    // 🔹 라인트레이스 실행
    bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_Visibility, Params);

    // 🔹 Trail 이펙트 (미리 만든 컴포넌트 사용)
    if (ChargeTrailComponent && MuzzleLocation)
    {
        FVector Start = MuzzleLocation->GetComponentLocation();
        FVector End = bHit ? Hit.ImpactPoint : Start + CameraRotation.Vector() * 10000.0f;

        // 위치 및 방향 설정
        ChargeTrailComponent->SetWorldLocation(Start);
        ChargeTrailComponent->SetWorldRotation((End - Start).Rotation());

        // Niagara User Parameter 설정
        ChargeTrailComponent->SetNiagaraVariableVec3(TEXT("User.start"), Start);
        ChargeTrailComponent->SetNiagaraVariableVec3(TEXT("User.end"), End);

        // 이펙트 재생
        ChargeTrailComponent->Activate(true);

        // ✅ 일정 시간 후 자동으로 이펙트 꺼주는 타이머
        GetWorld()->GetTimerManager().SetTimer(
            ChargeTrailDeactivateTimer,
            [this]()
            {
                if (ChargeTrailComponent)
                {
                    ChargeTrailComponent->Deactivate();
                }
            },
            0.5f, // 이펙트가 몇 초간 보일지 설정 (너 이펙트 길이에 맞게 조절)
            false // 반복 아님
        );
    }

    // 🔹 발사 사운드
    if (ChargeShotFireSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, ChargeShotFireSound, GetActorLocation());
    }

    // 🔹 총구 이펙트 재생
    if (ChargeShotMuzzleEffect && MuzzleLocation)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            GetWorld(),
            ChargeShotMuzzleEffect,
            MuzzleLocation->GetComponentLocation(),
            MuzzleLocation->GetComponentRotation()
        );
    }

    // 🔹 적중 시 처리
    if (bHit && Hit.GetActor())
    {
        AActor* HitActor = Hit.GetActor();

        // 피격 이펙트 재생
        if (ChargeShotImpactEffect)
        {
            UNiagaraFunctionLibrary::SpawnSystemAtLocation(
                GetWorld(),
                ChargeShotImpactEffect,
                Hit.ImpactPoint,
                Hit.ImpactNormal.Rotation()
            );
        }

        // 🚫 "PlayerVehicle" 태그를 가진 액터는 데미지 제외
        if (!HitActor->ActorHasTag("player"))
        {
            UGameplayStatics::ApplyDamage(
                HitActor,
                ChargeShotDamage,
                GetInstigatorController(),
                this,
                UDamageType::StaticClass()
            );
        }
    }

}




void AJYP_Turret::SetupTurretHUD()
{
    if (bHasSetupHUD) return; // 이미 실행되었으면 중복 실행 방지

    if (!CachedController2P)
    {
        UE_LOG(LogTemp, Error, TEXT("🚨 CachedController2P가 NULL입니다."));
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
    TurretHUD = CreateWidget<UTurretHUD>(CachedController2P, TurretHUDClass);

    if (!TurretHUD)
    {
        UE_LOG(LogTemp, Error, TEXT("🚨 TurretHUD 위젯 생성 실패!"));
        return;
    }

    // 🔹 UI를 2P 화면에 추가
    TurretHUD->AddToPlayerScreen(0);

    UE_LOG(LogTemp, Warning, TEXT("✅ TurretHUD 위젯 생성 성공!"));

    // 🔹 UI 업데이트 (탄약 & 캐논 상태)
  

    bHasSetupHUD = true; // HUD 설정 완료
}