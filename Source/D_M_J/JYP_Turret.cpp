#include "JYP_Turret.h"
#include "BulletProjectile.h"
#include "CannonProjectile.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

// Sets default values
AJYP_Turret::AJYP_Turret()
{
	PrimaryActorTick.bCanEverTick = true;

	// 터렛 몸체 초기화
	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	RootComponent = BaseMesh;

	// 포신 회전 중심 초기화
	BarrelPivot = CreateDefaultSubobject<USceneComponent>(TEXT("BarrelPivot"));
	BarrelPivot->SetupAttachment(BaseMesh);

	// 포신 초기화
	BarrelMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BarrelMesh"));
	BarrelMesh->SetupAttachment(BarrelPivot);

	// 발사 위치 초기화
	MuzzleLocation = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzleLocation"));
	MuzzleLocation->SetupAttachment(BarrelMesh);
	MuzzleLocation->SetRelativeLocation(FVector(100.0f, 0.0f, 0.0f)); // 포신 끝으로 위치 조정


	// UI 위젯 컴포넌트 생성
	ReloadWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("ReloadWidget"));
	ReloadWidget->SetupAttachment(BaseMesh); // 터렛 몸체에 부착
	ReloadWidget->SetWidgetSpace(EWidgetSpace::World); // 3D UI 설정
	ReloadWidget->SetDrawSize(FVector2D(400.0f, 200.0f)); // UI 크기 설정
	ReloadWidget->SetRelativeLocation(FVector(0, 100, 150)); // 터렛 옆에 배치


	// 초기값 설정
	bIsBulletReloading = false;
	bIsCannonReloading = false;
	CurrentBullets = MaxBullets;
}

// Called when the game starts or when spawned
void AJYP_Turret::BeginPlay()
{
	Super::BeginPlay();

	// 🔥 위젯이 생성되었는지 확인
	if (!ReloadWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("🔥 ReloadWidget이 생성되지 않음!"));
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("✅ ReloadWidget 생성됨!"));

	// 🔥 위젯이 정상적으로 설정되었는지 확인
	if (!ReloadWidget->GetWidget())
	{
		UE_LOG(LogTemp, Error, TEXT("🔥 ReloadWidget의 위젯 클래스가 설정되지 않음! 블루프린트 확인 필요!"));
		return;
	}

	UE_LOG(LogTemp, Warning, TEXT("✅ ReloadWidget에 위젯이 정상적으로 로드됨!"));

	UpdateReloadUI(); // 게임 시작 시 UI 업데이트
}

// Called every frame
void AJYP_Turret::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AJYP_Turret::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// 회전 입력
	PlayerInputComponent->BindAxis("TurretHorizontal", this, &AJYP_Turret::RotateBase);
	PlayerInputComponent->BindAxis("TurretVertical", this, &AJYP_Turret::RotateBarrel);

	// 발사 입력 (총알 - 누를 때/뗄 때)
	PlayerInputComponent->BindAction("FireBullet", IE_Pressed, this, &AJYP_Turret::StartFiringBullet);
	PlayerInputComponent->BindAction("FireBullet", IE_Released, this, &AJYP_Turret::StopFiringBullet);

	// 대포 발사 입력
	PlayerInputComponent->BindAction("FireCannon", IE_Pressed, this, &AJYP_Turret::FireCannon);
}

void AJYP_Turret::RotateBase(float Value)
{
	FRotator NewRotation = BaseMesh->GetRelativeRotation();
	NewRotation.Yaw += Value * BaseRotationSpeed * GetWorld()->DeltaTimeSeconds;
	BaseMesh->SetRelativeRotation(NewRotation);
}

void AJYP_Turret::RotateBarrel(float Value)
{
	FRotator NewRotation = BarrelPivot->GetRelativeRotation();
	NewRotation.Roll = FMath::Clamp(NewRotation.Roll + Value * BarrelRotationSpeed * GetWorld()->DeltaTimeSeconds, MinBarrelRoll, MaxBarrelRoll);
	BarrelPivot->SetRelativeRotation(NewRotation);
}

void AJYP_Turret::StartFiringBullet()
{
	if (bIsBulletReloading || CurrentBullets <= 0 || !BulletProjectileClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("Cannot start firing: Reloading or Invalid Class"));
		return;
	}

	// 총알 발사 타이머 시작
	GetWorldTimerManager().SetTimer(BulletFireTimerHandle, this, &AJYP_Turret::FireBullet, BulletFireRate, true);
}

void AJYP_Turret::StopFiringBullet()
{
	// 총알 발사 타이머 중지
	GetWorldTimerManager().ClearTimer(BulletFireTimerHandle);
}

void AJYP_Turret::FireBullet()
{
	if (bIsBulletReloading || CurrentBullets <= 0 || !BulletProjectileClass)
	{
		StopFiringBullet();
		return;
	}

	// 총알 스폰
	FVector SpawnLocation = MuzzleLocation->GetComponentLocation();
	FRotator SpawnRotation = MuzzleLocation->GetComponentRotation();

	ABulletProjectile* SpawnedBullet = GetWorld()->SpawnActor<ABulletProjectile>(BulletProjectileClass, SpawnLocation, SpawnRotation);
	if (!SpawnedBullet)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to spawn bullet"));
		return;

	}

	// 총알 개수 감소
	CurrentBullets--;
	UE_LOG(LogTemp, Log, TEXT("Bullet Fired. Remaining: %d"), CurrentBullets);
	UpdateReloadUI(); // UI 업데이트

	// 총알이 없으면 재장전 시작
	if (CurrentBullets <= 0)
	{
		StopFiringBullet();//먼저 타이머를 멈춘 후
		bIsBulletReloading = true; // 재장전 상태로 변경
		GetWorldTimerManager().SetTimer(BulletReloadTimerHandle, this, &AJYP_Turret::ReloadBullet, BulletReloadTime, false);
		UpdateReloadUI(); // UI 업데이트
	}
}

void AJYP_Turret::ReloadBullet()
{
	bIsBulletReloading = false;
	CurrentBullets = MaxBullets;
	UE_LOG(LogTemp, Log, TEXT("Bullet Reloaded. Bullets: %d"), CurrentBullets);
	UpdateReloadUI(); // UI 업데이트
}

void AJYP_Turret::FireCannon()
{
	if (bIsCannonReloading || !CannonProjectileClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("Cannot fire cannon: Reloading or Invalid Class"));
		return;
	}

	// 발사 위치와 회전
	FVector SpawnLocation = MuzzleLocation->GetComponentLocation();
	FRotator SpawnRotation = MuzzleLocation->GetComponentRotation();

	// 포탄 스폰
	ACannonProjectile* SpawnedCannon = GetWorld()->SpawnActor<ACannonProjectile>(CannonProjectileClass, SpawnLocation, SpawnRotation);
	if (!SpawnedCannon)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to spawn cannon projectile"));
		return;
	}

	// 대포 재장전 시작
	bIsCannonReloading = true;
	UpdateReloadUI(); // UI 업데이트
	GetWorldTimerManager().SetTimer(CannonReloadTimerHandle, this, &AJYP_Turret::ReloadCannon, CannonReloadTime, false);

	UE_LOG(LogTemp, Log, TEXT("Cannon Fired!"));
}

void AJYP_Turret::ReloadCannon()
{
	bIsCannonReloading = false;
	UE_LOG(LogTemp, Log, TEXT("Cannon Reloaded!"));
	UpdateReloadUI(); // UI 업데이트
}

void AJYP_Turret::UpdateReloadUI()
{
	if (!ReloadWidget || !ReloadWidget->GetWidget()) return;

	// 위젯을 가져와서 캐스트
	UReloadWidget* ReloadUI = Cast<UReloadWidget>(ReloadWidget->GetWidget());
	if (ReloadUI)
	{
		ReloadUI->UpdateUI(CurrentBullets, bIsBulletReloading, bIsCannonReloading);
	}
}
