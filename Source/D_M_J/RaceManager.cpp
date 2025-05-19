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
    //RemainingTime = 300.0f;  더이상 안씀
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
    if (RaceHUDClass && !RaceHUD)
    {
        RaceHUD = CreateWidget<URaceHUDWidget>(GetWorld(), RaceHUDClass);
        if (RaceHUD)
        {
            RaceHUD->AddToViewport();
            RaceHUD->SetVisibility(ESlateVisibility::Visible); // ✅ 항상 보이게 바꿈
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

// RaceManager.cpp

void ARaceManager::StartRace()
{
    if (!RaceStarted)
    {
        RaceStarted = true;
        RemainingTime = StartTime;  // ✅ 여기서 정확히 시간 넣어줌!
        CurrentLap = 0;
        CurrentCheckpointIndex = 0;

      

        UpdateRaceHUD();
        UE_LOG(LogTemp, Warning, TEXT("🚦 레이스 시작! 시간: %.1f"), RemainingTime);
    }
}


void ARaceManager::FinishRace(bool bClear)
{
    UE_LOG(LogTemp, Warning, TEXT("🏁 레이스 종료: %s"), bClear ? TEXT("클리어") : TEXT("실패"));


    // ✅ HUD 제거
    if (RaceHUD)
    {
        RaceHUD->SetVisibility(ESlateVisibility::Hidden);
    }

    //  결과 위젯 하나만 생성
    if (RaceResultWidgetClass)
    {
        UUserWidget* ResultWidget = CreateWidget<UUserWidget>(GetWorld(), RaceResultWidgetClass);
        if (ResultWidget)
        {
            ResultWidget->AddToViewport();
            
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("결과 위젯 클래스가 지정되지 않았습니다."));
    }

    // ✅ 체크포인트 다시 보이게
    for (AActor* Actor : RaceCheckpoints)
    {
        ARaceCheckpoint* Checkpoint = Cast<ARaceCheckpoint>(Actor);
        if (Checkpoint)
        {
            Checkpoint->ShowCheckpoint();
        }
    }

    RaceStarted = false;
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
        int32 TotalCheckpoints = RaceCheckpoints.Num();
        int32 CurrentCheckpoint = FMath::Clamp(CurrentCheckpointIndex, 0, TotalCheckpoints);

        // 레이스HUD currentlap 이랑 겹침지역 변수 이름을 다르게 해서 충돌 제거
        int32 DisplayedLap = FMath::Clamp(CurrentLap + 1, 1, MaxLaps);

        RaceHUD->UpdateRaceHUD(
            DisplayedLap,
            MaxLaps,
            CurrentCheckpoint,
            TotalCheckpoints,
            RemainingTime
        );
    }
}


void ARaceManager::AddScore(int32 Amount)
{
    CurrentScore = Amount;
    // UE_LOG(LogTemp, Log, TEXT("✅ 점수 추가됨: 현재 점수 = %d"), CurrentScore);
}
