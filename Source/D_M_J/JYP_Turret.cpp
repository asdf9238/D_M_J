#include "JYP_Turret.h"
#include "BulletProjectile.h"
#include "CannonProjectile.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Kismet/GameplayStatics.h"

AJYP_Turret::AJYP_Turret()
{
    PrimaryActorTick.bCanEverTick = true;

    // 터렛 본체 생성 및 설정
    BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
    RootComponent = BaseMesh;

    // 포신 회전 축
    BarrelPivot = CreateDefaultSubobject<USceneComponent>(TEXT("BarrelPivot"));
    BarrelPivot->SetupAttachment(BaseMesh);

    // 포신
    BarrelMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BarrelMesh"));
    BarrelMesh->SetupAttachment(BarrelPivot);

    // 총알 발사 위치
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

/// 터렛 회전 (차량에서 호출)
void AJYP_Turret::RotateTurret(float YawValue, float PitchValue)
{
    // 터렛 본체 회전 (Yaw)
    if (FMath::Abs(YawValue) > KINDA_SMALL_NUMBER)
    {
        FRotator NewRotation = BaseMesh->GetRelativeRotation();
        NewRotation.Yaw += YawValue * BaseRotationSpeed * GetWorld()->DeltaTimeSeconds;
        BaseMesh->SetRelativeRotation(NewRotation);
    }

    // 포신 회전 (Pitch)
    if (FMath::Abs(PitchValue) > KINDA_SMALL_NUMBER)
    {
        FRotator NewRotation = BarrelPivot->GetRelativeRotation();
        NewRotation.Roll = FMath::Clamp(
            NewRotation.Roll + PitchValue * BarrelRotationSpeed * GetWorld()->DeltaTimeSeconds,
            MinBarrelPitch,
            MaxBarrelPitch
        );
        BarrelPivot->SetRelativeRotation(NewRotation);
    }
}

/// 총알 발사 (차량에서 호출)
void AJYP_Turret::FireBullet()
{
    if (!BulletProjectileClass) return;

    FVector SpawnLocation = MuzzleLocation->GetComponentLocation();
    FRotator SpawnRotation = MuzzleLocation->GetComponentRotation();

    GetWorld()->SpawnActor<ABulletProjectile>(BulletProjectileClass, SpawnLocation, SpawnRotation);
}

/// 대포 발사 (차량에서 호출)
void AJYP_Turret::FireCannon()
{
    if (!CannonProjectileClass) return;

    FVector SpawnLocation = MuzzleLocation->GetComponentLocation();
    FRotator SpawnRotation = MuzzleLocation->GetComponentRotation();

    GetWorld()->SpawnActor<ACannonProjectile>(CannonProjectileClass, SpawnLocation, SpawnRotation);
}
