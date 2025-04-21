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



    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Race")
    float StartTime = 300.0f;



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

    // Race 완료 시 표시할 위젯 클래스

    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UUserWidget> RaceResultWidgetClass;



    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Race")
    bool RaceStarted;


    UFUNCTION(BlueprintCallable, Category = "Race")
    void StartRace();


    UFUNCTION(BlueprintCallable, Category = "Race")
    void FinishRace(bool bClear);

    UFUNCTION(BlueprintCallable, Category = "Race")
    bool IsCheckpointValid(int32 CheckpointID);

    void UpdateRaceHUD();
};
