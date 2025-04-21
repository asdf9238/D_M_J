#include "StartLine.h"
#include "RaceManager.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

AStartLine::AStartLine()
{
    PrimaryActorTick.bCanEverTick = false;

    CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
    RootComponent = CollisionBox;
    CollisionBox->SetBoxExtent(FVector(400.0f, 400.0f, 100.0f));
    CollisionBox->SetCollisionProfileName(TEXT("Trigger"));

    CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AStartLine::OnStartLineOverlap);
}

void AStartLine::BeginPlay()
{
    Super::BeginPlay();
}

// StartLine.cpp

void AStartLine::OnStartLineOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!OtherActor) return;

    APawn* PlayerPawn = Cast<APawn>(OtherActor);
    if (PlayerPawn && PlayerPawn->GetController<APlayerController>())
    {
        ARaceManager* RaceManager = Cast<ARaceManager>(UGameplayStatics::GetActorOfClass(GetWorld(), ARaceManager::StaticClass()));
        if (RaceManager && !RaceManager->RaceStarted)
        {
            // ✅ 여기에서 StartTime을 넘겨줌
            RaceManager->StartRace();
        }
    }
}
