#include "JYP_Turret.h"
#include "BulletProjectile.h"
#include "CannonProjectile.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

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
}

void AJYP_Turret::BeginPlay()
{
    Super::BeginPlay();
}

void AJYP_Turret::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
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

// 총알 발사 (자동 발사 가능)
void AJYP_Turret::FireBullet()
{
    if (bIsBulletReloading || CurrentBullets <= 0 || !BulletProjectileClass)
    {
        StopFiringBullet();  // 총알이 없거나 장전 중이면 발사 중지
        return;
    }

    // 총알 생성
    FVector SpawnLocation = MuzzleLocation->GetComponentLocation();
    FRotator SpawnRotation = MuzzleLocation->GetComponentRotation();
    GetWorld()->SpawnActor<ABulletProjectile>(BulletProjectileClass, SpawnLocation, SpawnRotation);

    // 총알 발사 사운드 재생
    if (BulletFireSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, BulletFireSound, GetActorLocation());
    }

    // 총알 개수 감소 및 상태 체크
    CurrentBullets--;
    UE_LOG(LogTemp, Log, TEXT("총알 발사! 남은 총알: %d"), CurrentBullets);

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
}

// 대포 발사 (단발)
void AJYP_Turret::FireCannon()
{
    if (bIsCannonReloading || !CannonProjectileClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("대포 발사 불가 (장전 중)"));
        return;
    }

    // 대포 생성
    FVector SpawnLocation = MuzzleLocation->GetComponentLocation();
    FRotator SpawnRotation = MuzzleLocation->GetComponentRotation();
    GetWorld()->SpawnActor<ACannonProjectile>(CannonProjectileClass, SpawnLocation, SpawnRotation);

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
}

// 대포 장전 완료
void AJYP_Turret::ReloadCannon()
{
    bIsCannonReloading = false;
    UE_LOG(LogTemp, Log, TEXT("대포 장전 완료"));
}
