#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FinishLine.generated.h"

UCLASS()
class D_M_J_API AFinishLine : public AActor
{
    GENERATED_BODY()

public:
    AFinishLine();

protected:
    virtual void BeginPlay() override;

public:
    // 충돌 감지를 위한 박스 컴포넌트
    UPROPERTY(VisibleAnywhere, Category = "Finish Line")
    class UBoxComponent* CollisionBox;

    UPROPERTY()
    class ARaceManager* CachedRaceManager;

    // 피니시 라인 통과 처리
    UFUNCTION()
    void OnFinishLineOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
