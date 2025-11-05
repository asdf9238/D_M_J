#include "FinishLine.h"
#include "RaceManager.h"
#include "RaceCheckpoint.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "GameplayLoggerSubsystem.h"

AFinishLine::AFinishLine()
{
    PrimaryActorTick.bCanEverTick = false;

    // ✅ 충돌 박스 생성 및 설정
    CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
    RootComponent = CollisionBox;
    CollisionBox->SetBoxExtent(FVector(300.0f, 300.0f, 100.0f));
    CollisionBox->SetCollisionProfileName(TEXT("Trigger"));

    // ✅ 충돌 이벤트 등록
    CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AFinishLine::OnFinishLineOverlap);
}

void AFinishLine::BeginPlay()
{
    Super::BeginPlay();

    // ✅ RaceManager 찾기
    CachedRaceManager = Cast<ARaceManager>(UGameplayStatics::GetActorOfClass(GetWorld(), ARaceManager::StaticClass()));

    if (!CachedRaceManager)
    {
        UE_LOG(LogTemp, Error, TEXT("❌ FinishLine: RaceManager를 찾을 수 없습니다!"));
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("✅ FinishLine에서 RaceManager 찾음!"));
    }
}

void AFinishLine::OnFinishLineOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!OtherActor) return;

    APawn* PlayerPawn = Cast<APawn>(OtherActor);
    if (PlayerPawn && PlayerPawn->GetController<APlayerController>())
    {
        if (!CachedRaceManager)
        {
            UE_LOG(LogTemp, Error, TEXT("🚨 FinishLine: RaceManager가 비어 있음!"));
            return;
        }

        // ✅ 체크포인트를 다 안 거쳤으면 종료 금지
        if (CachedRaceManager->CurrentCheckpointIndex < CachedRaceManager->RaceCheckpoints.Num())
        {
            UE_LOG(LogTemp, Warning, TEXT("🚨 부정행위 감지! 모든 체크포인트를 지나지 않음!"));
            return;
        }

        // ✅ 현재 랩 증가
        CachedRaceManager->CurrentLap++;

        // ✅ 점수 증가
        CachedRaceManager->AddScore(CachedRaceManager->ScorePerLap);

        // ✅ 랩 클리어 로그 추가
        UGameplayLoggerSubsystem* Logger = GetGameInstance()->GetSubsystem<UGameplayLoggerSubsystem>();
        if (Logger)
        {
            Logger->AddLapClearTimestamp(); // 이 시점이 Lap 클리어 시각
        }

        // ✅ 마지막 랩인지 확인
        if (CachedRaceManager->CurrentLap >= CachedRaceManager->MaxLaps)
        {
            CachedRaceManager->FinishRace(true); // 클리어 처리
            UE_LOG(LogTemp, Warning, TEXT("🏁 레이스 클리어!"));
        }
        else
        {
            // 다음 랩을 위해 체크포인트 리셋
            CachedRaceManager->CurrentCheckpointIndex = 0;

            for (AActor* Actor : CachedRaceManager->RaceCheckpoints)
            {
                ARaceCheckpoint* Checkpoint = Cast<ARaceCheckpoint>(Actor);
                if (Checkpoint)
                {
                    Checkpoint->ShowCheckpoint();
                }
            }

            CachedRaceManager->UpdateRaceHUD();
            UE_LOG(LogTemp, Warning, TEXT("🏁 랩 %d 완료!"), CachedRaceManager->CurrentLap);
        }
    }
}


