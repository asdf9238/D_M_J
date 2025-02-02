#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CannonProjectile.generated.h"

UCLASS()
class D_M_J_API ACannonProjectile : public AActor
{
    GENERATED_BODY()

public:
    // Sets default values for this actor's properties
    ACannonProjectile();

protected:
    // Called when the game starts or when spawned
    virtual void BeginPlay() override;

public:
    // Called every frame
    virtual void Tick(float DeltaTime) override;

    // 충돌 이벤트
    UFUNCTION()
    void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

protected:
    /** 발사체 메시 */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* ProjectileMesh;

    /** 발사체 충돌 컴포넌트 */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class USphereComponent* CollisionComponent;

    /** 발사체 이동 컴포넌트 */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UProjectileMovementComponent* ProjectileMovement;

    /** 발사 이펙트 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
    UParticleSystem* LaunchEffect;

    /** 충돌 이펙트 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
    UParticleSystem* ImpactEffect;

    /** 연기 트레일 파티클 */
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Effects")
    class UParticleSystemComponent* SmokeTrail;

    /** 데미지 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
    float Damage = 50.0f;

    /** 발사체 수명 (초 단위) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lifetime")
    float LifeSpan = 5.0f; // 기본값: 5초
};
