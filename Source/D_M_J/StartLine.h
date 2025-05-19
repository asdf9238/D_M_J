#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StartLine.generated.h"

UCLASS()
class D_M_J_API AStartLine : public AActor
{
    GENERATED_BODY()

public:
    AStartLine();

protected:
    virtual void BeginPlay() override;

public:
    // 충돌 감지 박스
    UPROPERTY(VisibleAnywhere, Category = "Start Line")
    class UBoxComponent* CollisionBox;

    // StartLine.h

    UPROPERTY(EditAnywhere, Category = "Race")
    float StartTime = 300.0f;  

    UPROPERTY()
    class ARaceManager* CachedRaceManager;


    // 출발 시 타이머 시작
    UFUNCTION()
    void OnStartLineOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
