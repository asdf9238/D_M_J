#include "BulletProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Particles/ParticleSystem.h"
#include "Particles/ParticleSystemComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h" // 사운드 관련 헤더 추가

// 생성자
ABulletProjectile::ABulletProjectile()
{
    // 충돌 컴포넌트 설정
    CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
    CollisionComponent->InitSphereRadius(10.0f);
    CollisionComponent->SetCollisionProfileName(TEXT("BlockAllDynamic"));
    CollisionComponent->OnComponentHit.AddDynamic(this, &ABulletProjectile::OnHit);
    RootComponent = CollisionComponent;

    // 메시 컴포넌트 설정
    ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMesh"));
    ProjectileMesh->SetupAttachment(RootComponent);

    // 이동 컴포넌트 설정 (속도 및 중력 적용)
    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
    ProjectileMovement->UpdatedComponent = CollisionComponent;
    ProjectileMovement->InitialSpeed = 3000.0f;
    ProjectileMovement->MaxSpeed = 3000.0f;
    ProjectileMovement->bRotationFollowsVelocity = true;
    ProjectileMovement->ProjectileGravityScale = 0.0f; // 중력 비활성화

    // 연기 트레일 설정
    SmokeTrail = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("SmokeTrail"));
    SmokeTrail->SetupAttachment(ProjectileMesh);
    SmokeTrail->bAutoActivate = false; // 필요할 때만 활성화
}

// 게임 시작 시 호출
void ABulletProjectile::BeginPlay()
{
    Super::BeginPlay();

    // 총알 자동 삭제 시간 설정
    SetLifeSpan(LifeSpan);

    // 발사 이펙트 재생
    if (LaunchEffect)
    {
        UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), LaunchEffect, GetActorLocation(), GetActorRotation(), true);
    }

    // 연기 트레일 활성화
    if (SmokeTrail)
    {
        SmokeTrail->Activate();
    }
}

// 매 프레임 호출 (현재 필요 없음)
void ABulletProjectile::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

// 충돌 이벤트 처리
void ABulletProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    // 어떤 오브젝트에 맞든 피격 소리 & 이펙트 실행
    if (BulletImpactSound)
    {
        UGameplayStatics::PlaySoundAtLocation(this, BulletImpactSound, Hit.ImpactPoint);
    }

    if (ImpactEffect)
    {
        UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ImpactEffect, Hit.ImpactPoint, Hit.ImpactNormal.Rotation(), true);
    }

    // 데미지는 특정 대상(적, 파괴 가능한 오브젝트)에게만 적용
    if (OtherActor && OtherActor != this && OtherActor->CanBeDamaged())
    {
        UGameplayStatics::ApplyDamage(OtherActor, Damage, GetInstigatorController(), this, nullptr);
    }

    // 연기 트레일 비활성화
    if (SmokeTrail)
    {
        SmokeTrail->Deactivate();
    }

    // 총알 제거
    Destroy();
}
