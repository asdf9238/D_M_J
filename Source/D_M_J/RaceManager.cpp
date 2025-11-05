#include "RaceManager.h"
#include "RaceCheckpoint.h"
#include "FinishLine.h"
#include "RaceHUDWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "GameplayLoggerSubsystem.h"

ARaceManager::ARaceManager()
{
    PrimaryActorTick.bCanEverTick = true;

    // ✅ 초기값 설정
    CurrentLap = 0;
    CurrentCheckpointIndex = 0;
    RaceStarted = false;
}

void ARaceManager::BeginPlay()
{
    Super::BeginPlay();

    // ✅ 일정 시간 뒤에 HUD 한번 강제 갱신
    FTimerHandle TimerHandle;
    GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &ARaceManager::UpdateRaceHUD, 0.1f, false);

    // ✅ 맵에 있는 모든 체크포인트를 찾아서 순서대로 정렬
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

    // ✅ HUD 생성
    if (RaceHUDClass && !RaceHUD)
    {
        RaceHUD = CreateWidget<URaceHUDWidget>(GetWorld(), RaceHUDClass);
        if (RaceHUD)
        {
            RaceHUD->AddToViewport();
            RaceHUD->SetVisibility(ESlateVisibility::Visible);
        }
    }
}

void ARaceManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!RaceStarted) return;

    if (RemainingTime > 0)
    {
        RemainingTime -= DeltaTime;
        UpdateRaceHUD();
    }
    else
    {
        // ✅ 타임오버 시 실패로 종료
        FinishRace(false);
    }
}

void ARaceManager::StartRace()
{
    if (!RaceStarted)
    {
        RaceStarted = true;
        RemainingTime = StartTime;
        CurrentLap = 0;
        CurrentCheckpointIndex = 0;

        UpdateRaceHUD();

        UE_LOG(LogTemp, Warning, TEXT("🚦 레이스 시작! 시간: %.1f"), RemainingTime);

        StartRaceTimestamp = GetWorld()->GetTimeSeconds();


        // ✅ 로그 시스템 시작
        UGameplayLoggerSubsystem* Logger = GetGameInstance()->GetSubsystem<UGameplayLoggerSubsystem>();
        if (Logger)
        {
            Logger->BeginRaceLogging(); // 첫 시각 기록
        }
    }
}

void ARaceManager::AddRemainingTime(float TimeToAdd)
{
    RemainingTime += TimeToAdd;

    UpdateRaceHUD();

    UE_LOG(LogTemp, Log, TEXT("⏱️ 레이스 시간 +%.1f초 추가됨! 현재 남은 시간: %.1f초"), TimeToAdd, RemainingTime);
}


void ARaceManager::FinishRace(bool bClear)
{
    UE_LOG(LogTemp, Warning, TEXT("🏁 레이스 종료: %s"), bClear ? TEXT("클리어") : TEXT("실패"));

    // ✅ HUD 숨기기
    if (RaceHUD)
    {
        RaceHUD->SetVisibility(ESlateVisibility::Hidden);
    }

    // ✅ 결과 위젯 표시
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
        UE_LOG(LogTemp, Error, TEXT("❌ 결과 위젯 클래스가 지정되지 않았습니다."));
    }

    // ✅ 모든 체크포인트 다시 보이게 하기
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

    // ✅ 로그 저장: 결과 + 시간 기록 후 저장
    UGameplayLoggerSubsystem* Logger = GetGameInstance()->GetSubsystem<UGameplayLoggerSubsystem>();
    if (Logger)
    {
        FString Result = bClear ? TEXT("Clear") : TEXT("Fail");
        float ActualDuration = GetWorld()->GetTimeSeconds() - StartRaceTimestamp;

        Logger->SetRaceResultData(Result, RemainingTime, ActualDuration);
        Logger->SaveAllGameplayData();
    }
}

bool ARaceManager::IsCheckpointValid(int32 CheckpointID)
{
    UE_LOG(LogTemp, Warning, TEXT("현재 체크포인트: %d, 입력된 체크포인트: %d"), CurrentCheckpointIndex, CheckpointID);

    if (CheckpointID == CurrentCheckpointIndex + 1)
    {
        CurrentCheckpointIndex++;
        UpdateRaceHUD();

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
