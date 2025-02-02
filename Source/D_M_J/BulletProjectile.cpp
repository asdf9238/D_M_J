#include "BulletProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Particles/ParticleSystem.h"
#include "Particles/ParticleSystemComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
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

    // 이동 컴포넌트 설정
    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
    ProjectileMovement->UpdatedComponent = CollisionComponent;
    ProjectileMovement->InitialSpeed = 3000.0f;
    ProjectileMovement->MaxSpeed = 3000.0f;
    ProjectileMovement->bRotationFollowsVelocity = true;
    ProjectileMovement->ProjectileGravityScale = 0.0f; // 중력 비활성화

    // 연기 트레일 설정
    SmokeTrail = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("SmokeTrail"));
    SmokeTrail->SetupAttachment(ProjectileMesh); // 메시 컴포넌트에 부착
    SmokeTrail->bAutoActivate = false; // 발사 시 활성화
}

// Called when the game starts or when spawned
void ABulletProjectile::BeginPlay()
{
    Super::BeginPlay();

    // 발사체 수명 설정
    SetLifeSpan(LifeSpan);

    // 발사 이펙트 재생
    if (LaunchEffect)
    {
        UGameplayStatics::SpawnEmitterAtLocation(
            GetWorld(),
            LaunchEffect,
            GetActorLocation(),
            GetActorRotation(),
            true // bAutoDestroy 설정
        );
    }

    // 연기 트레일 활성화
    if (SmokeTrail)
    {
        SmokeTrail->Activate();
    }
}

void ABulletProjectile::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void ABulletProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    // 충돌 이펙트 재생
    if (ImpactEffect)
    {
        UGameplayStatics::SpawnEmitterAtLocation(
            GetWorld(),
            ImpactEffect,
            Hit.ImpactPoint,
            Hit.ImpactNormal.Rotation(),
            true // bAutoDestroy 설정
        );
    }

    // 데미지 적용
    if (OtherActor && OtherActor != this)
    {
        UGameplayStatics::ApplyDamage(OtherActor, Damage, GetInstigatorController(), this, nullptr);
    }

    // 연기 트레일 비활성화
    if (SmokeTrail)
    {
        SmokeTrail->Deactivate();
    }

    Destroy();
}
