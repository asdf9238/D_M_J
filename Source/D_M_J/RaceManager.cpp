#include "RaceManager.h"
#include "RaceCheckpoint.h"
#include "FinishLine.h"
#include "RaceHUDWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"

ARaceManager::ARaceManager()
{
    PrimaryActorTick.bCanEverTick = true;

    // ✅ 블루프린트에서 값을 설정할 것이므로 기본값을 설정하지 않음
    RemainingTime = 300.0f;
    CurrentLap = 0;
    CurrentCheckpointIndex = 0;
    RaceStarted = false;
}

void ARaceManager::BeginPlay()
{
    Super::BeginPlay();

    // ✅ 블루프린트 값이 반영된 후 UI 업데이트 보장
    FTimerHandle TimerHandle;
    GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &ARaceManager::UpdateRaceHUD, 0.1f, false);

    // 🚗 모든 체크포인트 찾기
    TArray<AActor*> FoundCheckpoints;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ARaceCheckpoint::StaticClass(), FoundCheckpoints);

    FoundCheckpoints.Sort([](const AActor& A, const AActor& B) {
        const ARaceCheckpoint* CheckpointA = Cast<const ARaceCheckpoint>(&A);
        const ARaceCheckpoint* CheckpointB = Cast<const ARaceCheckpoint>(&B);
        return CheckpointA && CheckpointB && CheckpointA->CheckpointID < CheckpointB->CheckpointID;
        });

    for (AActor* Actor : FoundCheckpoints)
    {
        RaceCheckpoints.Add(Actor);
    }

    // ✅ UI 생성 (이전 코드와 동일)
    if (RaceHUDClass)
    {
        UUserWidget* HUDWidget = CreateWidget<UUserWidget>(GetWorld(), RaceHUDClass);
        if (HUDWidget)
        {
            HUDWidget->AddToViewport();
            RaceHUD = Cast<URaceHUDWidget>(HUDWidget);
        }
    }
}

void ARaceManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!RaceStarted)
    {
        return;
    }

    if (RemainingTime > 0)
    {
        RemainingTime -= DeltaTime;
        UpdateRaceHUD();
    }
    else
    {
        FinishRace(false);
    }
}

void ARaceManager::StartRace(float StartTime)
{
    if (!RaceStarted)
    {
        RaceStarted = true;
        RemainingTime = StartTime;
        CurrentLap = 0;
        CurrentCheckpointIndex = 0;
        UpdateRaceHUD();
        UE_LOG(LogTemp, Warning, TEXT("🚦 레이스 시작!"));
    }
}

void ARaceManager::FinishRace(bool bClear)
{
    if (bClear)
    {
        UE_LOG(LogTemp, Warning, TEXT("🏁 레이스 클리어!"));
        UGameplayStatics::OpenLevel(this, FName("SelectTrack"));
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("🏁 레이스 오버 - Retire!"));
    }

    // ✅ 모든 체크포인트 다시 보이게 설정 (랩을 돌면 체크포인트 리셋)
    for (AActor* Actor : RaceCheckpoints)
    {
        ARaceCheckpoint* Checkpoint = Cast<ARaceCheckpoint>(Actor);
        if (Checkpoint)
        {
            Checkpoint->ShowCheckpoint();
        }
    }
    CurrentLap = FMath::Clamp(CurrentLap, 0, MaxLaps);
    UpdateRaceHUD();
   
}


bool ARaceManager::IsCheckpointValid(int32 CheckpointID)
{
    UE_LOG(LogTemp, Warning, TEXT("현재 체크포인트: %d, 입력된 체크포인트: %d"), CurrentCheckpointIndex, CheckpointID);

    if (CheckpointID == CurrentCheckpointIndex + 1)  // 올바른 체크포인트 순서인지 확인
    {
        CurrentCheckpointIndex++;  // ✅ 체크포인트 인덱스 증가
        UpdateRaceHUD();  // ✅ UI 즉시 업데이트
        UE_LOG(LogTemp, Warning, TEXT("✅ 체크포인트 %d 통과!"), CurrentCheckpointIndex);
        return true;
    }

    UE_LOG(LogTemp, Warning, TEXT("🚨 부정행위 감지! 체크포인트를 건너뜀!"));
    return false;
}

void ARaceManager::UpdateRaceHUD()
{
    if (RaceHUD)
    {
        int32 CheckpointsLeft = RaceCheckpoints.Num() - CurrentCheckpointIndex;
        RaceHUD->UpdateRaceHUD(MaxLaps - CurrentLap, CheckpointsLeft, RemainingTime);
    }
}
