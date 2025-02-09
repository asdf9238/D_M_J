#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RaceManager.generated.h"

UCLASS()
class D_M_J_API ARaceManager : public AActor
{
    GENERATED_BODY()

public:
    ARaceManager();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Race")
    float RemainingTime;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Race")
    int32 MaxLaps;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Race")
    int32 CurrentLap;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Race")
    TArray<AActor*> RaceCheckpoints;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Race")
    int32 CurrentCheckpointIndex;

    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UUserWidget> RaceHUDClass;

    UPROPERTY()
    class URaceHUDWidget* RaceHUD;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Race")
    bool RaceStarted;

    UFUNCTION(BlueprintCallable, Category = "Race")
    void StartRace(float StartTime);

    UFUNCTION(BlueprintCallable, Category = "Race")
    void FinishRace(bool bClear);

    UFUNCTION(BlueprintCallable, Category = "Race")
    bool IsCheckpointValid(int32 CheckpointID);

    void UpdateRaceHUD();
};
