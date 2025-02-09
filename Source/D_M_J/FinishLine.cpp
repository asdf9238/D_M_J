#include "FinishLine.h"
#include "RaceManager.h"
#include "RaceCheckpoint.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

AFinishLine::AFinishLine()
{
    PrimaryActorTick.bCanEverTick = false;

    // 충돌 박스 생성
    CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
    RootComponent = CollisionBox;
    CollisionBox->SetBoxExtent(FVector(300.0f, 300.0f, 100.0f));
    CollisionBox->SetCollisionProfileName(TEXT("Trigger"));

    // 충돌 이벤트 바인딩
    CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AFinishLine::OnFinishLineOverlap);
}

void AFinishLine::BeginPlay()
{
    Super::BeginPlay();
}

void AFinishLine::OnFinishLineOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!OtherActor) return;

    APawn* PlayerPawn = Cast<APawn>(OtherActor);
    if (PlayerPawn && PlayerPawn->GetController<APlayerController>())
    {
        ARaceManager* RaceManager = Cast<ARaceManager>(UGameplayStatics::GetActorOfClass(GetWorld(), ARaceManager::StaticClass()));
        if (RaceManager)
        {
            if (RaceManager->CurrentCheckpointIndex < RaceManager->RaceCheckpoints.Num())
            {
                UE_LOG(LogTemp, Warning, TEXT("🚨 부정행위 감지! 모든 체크포인트를 지나지 않음!"));
                return;
            }

            RaceManager->CurrentLap++;

            if (RaceManager->CurrentLap >= RaceManager->MaxLaps)
            {
                RaceManager->FinishRace(true);
                UE_LOG(LogTemp, Warning, TEXT("🏁 레이스 클리어!"));
            }
            else
            {
                RaceManager->CurrentCheckpointIndex = 0;

                // ✅ 새로운 랩 시작 시 모든 체크포인트 다시 보이기
                for (AActor* Actor : RaceManager->RaceCheckpoints)
                {
                    ARaceCheckpoint* Checkpoint = Cast<ARaceCheckpoint>(Actor);
                    if (Checkpoint)
                    {
                        Checkpoint->ShowCheckpoint();
                    }
                }

                RaceManager->UpdateRaceHUD();
                UE_LOG(LogTemp, Warning, TEXT("🏁 랩 %d 완료!"), RaceManager->CurrentLap);
            }
        }
    }
}



