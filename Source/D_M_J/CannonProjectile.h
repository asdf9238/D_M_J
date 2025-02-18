#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Sound/SoundBase.h" // 사운드 관련 헤더 추가
#include "CannonProjectile.generated.h"

UCLASS()
class D_M_J_API ACannonProjectile : public AActor
{
    GENERATED_BODY()

public:
    // 생성자
    ACannonProjectile();

protected:
    // 게임 시작 시 호출
    virtual void BeginPlay() override;

public:
    // 매 프레임 호출
    virtual void Tick(float DeltaTime) override;

    // 충돌 이벤트 처리
    UFUNCTION()
    void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

protected:
    /** 포탄 메시 (모양을 나타내는 메시) */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UStaticMeshComponent* ProjectileMesh;

    /** 포탄 충돌 감지 컴포넌트 */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class USphereComponent* CollisionComponent;

    /** 포탄 이동을 담당하는 컴포넌트 */
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UProjectileMovementComponent* ProjectileMovement;

    /** 발사 시 재생될 이펙트 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
    UParticleSystem* LaunchEffect;

    /** 충돌 시 재생될 이펙트 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
    UParticleSystem* ImpactEffect;

    /** 연기 트레일 이펙트 */
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Effects")
    class UParticleSystemComponent* SmokeTrail;

    /** 포탄이 가하는 데미지 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
    float Damage = 50.0f;

    /** 포탄의 수명 (초 단위) */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lifetime")
    float LifeSpan = 5.0f;

    /** 🔊 포탄이 맞았을 때 나는 피격 소리 */
    UPROPERTY(EditAnywhere, Category = "Sound")
    USoundBase* CannonImpactSound;
};
