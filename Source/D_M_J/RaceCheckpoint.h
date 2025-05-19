#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RaceCheckpoint.generated.h"

class UStaticMeshComponent;
class UBoxComponent;

UCLASS()
class D_M_J_API ARaceCheckpoint : public AActor
{
    GENERATED_BODY()

public:
    ARaceCheckpoint();

protected:
    virtual void BeginPlay() override;

public:
    UPROPERTY(VisibleAnywhere, Category = "Checkpoint")
    UBoxComponent* CollisionBox;

    UPROPERTY(VisibleAnywhere, Category = "Checkpoint")
    UStaticMeshComponent* CheckpointMesh;  // ✅ 체크포인트 메시 추가

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Checkpoint")
    int32 CheckpointID;

    UPROPERTY()
    class ARaceManager* CachedRaceManager;

    UFUNCTION()
    void OnCheckpointOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    // ✅ 메시 보이기/숨기기 함수 추가
    void ShowCheckpoint();
    void HideCheckpoint();
};
