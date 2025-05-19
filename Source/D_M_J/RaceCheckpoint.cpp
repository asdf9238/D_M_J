#include "RaceCheckpoint.h"
#include "RaceManager.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

ARaceCheckpoint::ARaceCheckpoint()
{
    PrimaryActorTick.bCanEverTick = false;

    CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
    RootComponent = CollisionBox;
    CollisionBox->SetBoxExtent(FVector(200.0f, 200.0f, 100.0f));
    CollisionBox->SetCollisionProfileName(TEXT("Trigger"));

    CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ARaceCheckpoint::OnCheckpointOverlap);

    CheckpointMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CheckpointMesh"));  // ✅ 메시 추가
    CheckpointMesh->SetupAttachment(RootComponent);

    CheckpointID = 0;
}

void ARaceCheckpoint::BeginPlay()
{
    Super::BeginPlay();

    CachedRaceManager = Cast<ARaceManager>(UGameplayStatics::GetActorOfClass(GetWorld(), ARaceManager::StaticClass()));

    if (!CachedRaceManager)
    {
        UE_LOG(LogTemp, Error, TEXT("❌ RaceManager를 찾을 수 없습니다!"));
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("✅ RaceManager 찾음!"));
    }

}

// ✅ 체크포인트 메시 숨기기
void ARaceCheckpoint::HideCheckpoint()
{
    CheckpointMesh->SetVisibility(false);
}

// ✅ 체크포인트 메시 보이기
void ARaceCheckpoint::ShowCheckpoint()
{
    CheckpointMesh->SetVisibility(true);
}

void ARaceCheckpoint::OnCheckpointOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!OtherActor) return;

    APawn* PlayerPawn = Cast<APawn>(OtherActor);
    if (PlayerPawn && PlayerPawn->GetController<APlayerController>())
    {
        ARaceManager* RaceManager = Cast<ARaceManager>(UGameplayStatics::GetActorOfClass(GetWorld(), ARaceManager::StaticClass()));

        if (!CachedRaceManager)
        {
            UE_LOG(LogTemp, Error, TEXT("🚨 RaceManager가 비어 있음!"));
            return;
        }

        if (CachedRaceManager->IsCheckpointValid(CheckpointID))
        {
            HideCheckpoint();
            CachedRaceManager->UpdateRaceHUD();
        }
    }
}

