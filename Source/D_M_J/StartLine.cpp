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

    CachedRaceManager = Cast<ARaceManager>(UGameplayStatics::GetActorOfClass(GetWorld(), ARaceManager::StaticClass()));

    if (!CachedRaceManager)
    {
        UE_LOG(LogTemp, Error, TEXT("❌ RaceManager를 찾을 수 없습니다!"));
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("✅ StartLine에서 RaceManager 찾음!"));
    }


}

// StartLine.cpp

void AStartLine::OnStartLineOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!OtherActor) return;

    APawn* PlayerPawn = Cast<APawn>(OtherActor);
    if (PlayerPawn && PlayerPawn->GetController<APlayerController>())
    {
        if (!CachedRaceManager)
        {
            UE_LOG(LogTemp, Error, TEXT("🚨 StartLine: RaceManager가 비어 있음!"));
            return;
        }

        if (!CachedRaceManager->RaceStarted)
        {
            CachedRaceManager->StartRace();
        }
    }
}
