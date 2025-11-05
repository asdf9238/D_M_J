#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameplayLoggerSubsystem.generated.h"

/**
 * ✅ AI 플레이 로그 저장용 - 터렛 데이터
 */
USTRUCT(BlueprintType)
struct FTurretPlayData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly)
    FString TrackName;

    UPROPERTY(BlueprintReadOnly)
    int32 PlayCount = 0;

    UPROPERTY(BlueprintReadOnly)
    float TotalLaserTime = 0.0f;

    UPROPERTY(BlueprintReadOnly)
    float TotalChargeShotHoldingTime = 0.0f;

    UPROPERTY(BlueprintReadOnly)
    int32 ChargeShotCount = 0;

    UPROPERTY(BlueprintReadOnly)
    float TotalDamage = 0.0f;

    UPROPERTY(BlueprintReadOnly)
    int32 DriftCount = 0;

    UPROPERTY(BlueprintReadOnly)
    int32 HandBrakeCount = 0;

    UPROPERTY(BlueprintReadOnly)
    FString PlayMode;

    UPROPERTY(BlueprintReadOnly)
    float TotalThrottleHoldTime = 0.0f;

    UPROPERTY(BlueprintReadOnly)
    float TotalBrakeHoldTime = 0.0f;

    UPROPERTY(BlueprintReadOnly)
    float TotalSteeringHoldTime = 0.0f;

    UPROPERTY(BlueprintReadOnly)
    float AverageSpeed = 0.0f;

    // ✅ AI 차량 처치 수
    UPROPERTY(BlueprintReadOnly)
    int32 AICarKillCount = 0;

    // ✅ FTurretPlayData 안에 추가:
    UPROPERTY(BlueprintReadOnly)
    int32 SlowPadTriggerCount = 0;

    UPROPERTY(BlueprintReadOnly)
    float MaxSpeed = 0.0f;

    UPROPERTY(BlueprintReadOnly)
    int32 RespawnCount = 0;  // ✅ R키 리스폰 카운트

    UPROPERTY(BlueprintReadOnly)
    int32 PlayerAICollisionCount = 0;  // ✅ 플레이어- AI 충돌 횟수

    UPROPERTY(BlueprintReadOnly)
    float RemainingHP = 0.0f;

    UPROPERTY(BlueprintReadOnly)
    int32 DeathCount = 0;


};

/**
 * ✅ 레이스 로그 데이터 구조체
 */
USTRUCT(BlueprintType)
struct FRacePlayData
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly)
    FString RaceResult;

    UPROPERTY(BlueprintReadOnly)
    float RemainingTimeAtFinish = 0.0f;

    UPROPERTY(BlueprintReadOnly)
    float TotalRaceDuration = 0.0f;

    UPROPERTY(BlueprintReadOnly)
    TArray<float> LapTimes;

    UPROPERTY(BlueprintReadOnly)
    TArray<FString> LapClearTimestamps;
};

/**
 * ✅ 전체 플레이 로그 관리 서브시스템
 */
UCLASS()
class D_M_J_API UGameplayLoggerSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:

    /** ===================== ✅ 트랙 및 모드 시작 ===================== */

    UFUNCTION(BlueprintCallable)
    void BeginPlayOnTrack(const FString& TrackName);

    UFUNCTION(BlueprintCallable)
    void SetPlayMode(const FString& Mode);  // 로비 UI에서 호출됨 (듀얼/솔로)

    /** ===================== ✅ 차량 입력 기록 ===================== */

    UFUNCTION(BlueprintCallable)
    void SetVehicleInputHoldTimes(float ThrottleTime, float BrakeTime, float SteeringTime);

    UFUNCTION(BlueprintCallable)
    void AddSpeedSample(float SpeedKmh);

    UFUNCTION(BlueprintCallable)
    void AddSpeedSampleWithMaxCheck(float SpeedKmh);


    /** ===================== ✅ 터렛 전투 관련 기록 ===================== */

    UFUNCTION(BlueprintCallable)
    void AddLaserTime(float TimeDelta);

    UFUNCTION(BlueprintCallable)
    void AddChargeHoldingTime(float DeltaTime);

    UFUNCTION(BlueprintCallable)
    void IncrementChargeShot();

    UFUNCTION(BlueprintCallable)
    void AddDamage(float Damage);

    /** ===================== ✅ 차량 동작 이벤트 카운트 ===================== */

    UFUNCTION(BlueprintCallable)
    void IncrementDrift();

    UFUNCTION(BlueprintCallable)
    void IncrementHandBrake();

    UFUNCTION(BlueprintCallable)
    void IncrementRespawnCount();  // ✅ 외부에서 호출할 함수

    UFUNCTION(BlueprintCallable)
    void SetRemainingHP(float HP);

    UFUNCTION(BlueprintCallable)
    void IncrementDeathCount();



    /** ===================== ✅ AI 관련 카운트 ===================== */

    UFUNCTION(BlueprintCallable)
    void IncrementAICarKillCount();

    UFUNCTION(BlueprintCallable)
    void IncrementSlowPadTriggerCount();

    UFUNCTION(BlueprintCallable)
    void IncrementPlayerAICollisionCount();


    /** ===================== ✅ 레이스 관련 기록 ===================== */

    UFUNCTION(BlueprintCallable)
    void BeginRaceLogging();

    UFUNCTION(BlueprintCallable)
    void AddLapClearTimestamp();

    UFUNCTION(BlueprintCallable)
    void SetRaceResultData(const FString& Result, float RemainingTime, float Duration);

    /** ===================== ✅ 로그 최종 저장 ===================== */

    UFUNCTION(BlueprintCallable)
    void SaveAllGameplayData();

private:

    /** ✅ 내부 저장 데이터 */
    FTurretPlayData CurrentPlay;
    FRacePlayData CurrentRace;

    /** ✅ 트랙별 플레이 횟수 관리 */
    TMap<FString, int32> TrackPlayCounts;

    /** ✅ 플레이 모드 (듀얼/솔로 임시 저장) */
    FString CachedPlayMode;

    /** ✅ 평균 속도 계산용 누적값 */
    float TotalSpeedSum = 0.0f;
    int32 SpeedSampleCount = 0;

    /** ✅ 로그 저장 함수 (내부) */
    void SaveCombinedLogToCSV();

    /** ✅ 타임스탬프 문자열 생성 */
    FString GetTimestamp() const;



};