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

        if (RaceManager)
        {
            if (RaceManager->IsCheckpointValid(CheckpointID))
            {
                HideCheckpoint();  // ✅ 체크포인트를 통과하면 메시 숨기기
                RaceManager->UpdateRaceHUD();
            }
        }
    }
}

