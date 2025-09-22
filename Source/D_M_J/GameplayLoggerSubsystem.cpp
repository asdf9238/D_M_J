#include "GameplayLoggerSubsystem.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

/** ✅ 트랙 시작 시 호출 (트랙 이름 + 플레이 카운트 초기화) */
void UGameplayLoggerSubsystem::BeginPlayOnTrack(const FString& TrackName)
{
    int32& PlayCount = TrackPlayCounts.FindOrAdd(TrackName);
    PlayCount++;

    CurrentPlay = {};
    CurrentPlay.TrackName = TrackName;
    CurrentPlay.PlayCount = PlayCount;
    CurrentPlay.PlayMode = CachedPlayMode;

    CurrentRace = {};
    TotalSpeedSum = 0.0f;
    SpeedSampleCount = 0;
}

/** ✅ 플레이 모드 설정 (로비에서 호출) */
void UGameplayLoggerSubsystem::SetPlayMode(const FString& Mode)
{
    CachedPlayMode = Mode;
}

/** ✅ 차량 입력 유지 시간 저장 */
void UGameplayLoggerSubsystem::SetVehicleInputHoldTimes(float ThrottleTime, float BrakeTime, float SteeringTime)
{
    CurrentPlay.TotalThrottleHoldTime = ThrottleTime;
    CurrentPlay.TotalBrakeHoldTime = BrakeTime;
    CurrentPlay.TotalSteeringHoldTime = SteeringTime;
}

/** ✅ 차량 평균 속도 샘플링 */
void UGameplayLoggerSubsystem::AddSpeedSample(float SpeedKmh)
{
    TotalSpeedSum += SpeedKmh;
    SpeedSampleCount++;

    if (SpeedSampleCount > 0)
    {
        CurrentPlay.AverageSpeed = TotalSpeedSum / SpeedSampleCount;
    }
    else
    {
        CurrentPlay.AverageSpeed = 0.0f;
    }
}

void UGameplayLoggerSubsystem::AddSpeedSampleWithMaxCheck(float SpeedKmh)
{
    TotalSpeedSum += SpeedKmh;
    SpeedSampleCount++;

    // 평균 속도 계산
    if (SpeedSampleCount > 0)
    {
        CurrentPlay.AverageSpeed = TotalSpeedSum / SpeedSampleCount;
    }

    // 최고 속도 갱신
    if (SpeedKmh > CurrentPlay.MaxSpeed)
    {
        CurrentPlay.MaxSpeed = SpeedKmh;
    }
}


/** ✅ 레이저 사용 시간 누적 */
void UGameplayLoggerSubsystem::AddLaserTime(float TimeDelta)
{
    CurrentPlay.TotalLaserTime += TimeDelta;
}

/** ✅ 차지샷 충전 시간 누적 */
void UGameplayLoggerSubsystem::AddChargeHoldingTime(float DeltaTime)
{
    CurrentPlay.TotalChargeShotHoldingTime += DeltaTime;
}

/** ✅ 차지샷 발사 수 증가 */
void UGameplayLoggerSubsystem::IncrementChargeShot()
{
    CurrentPlay.ChargeShotCount++;
}

/** ✅ 누적 데미지 기록 */
void UGameplayLoggerSubsystem::AddDamage(float Damage)
{
    CurrentPlay.TotalDamage += Damage;
}

/** ✅ 드리프트 입력 횟수 증가 */
void UGameplayLoggerSubsystem::IncrementDrift()
{
    CurrentPlay.DriftCount++;
}

/** ✅ 브레이크 입력 횟수 증가 */
void UGameplayLoggerSubsystem::IncrementHandBrake()
{
    CurrentPlay.HandBrakeCount++;
}

void UGameplayLoggerSubsystem::IncrementRespawnCount()
{
    CurrentPlay.RespawnCount++;
}


/** ✅ AI 차량 처치 수 증가 */
void UGameplayLoggerSubsystem::IncrementAICarKillCount()
{
    CurrentPlay.AICarKillCount++;
}

void UGameplayLoggerSubsystem::IncrementSlowPadTriggerCount()
{
    CurrentPlay.SlowPadTriggerCount++;
}

void UGameplayLoggerSubsystem::IncrementPlayerAICollisionCount()
{
    CurrentPlay.PlayerAICollisionCount++;
}


void UGameplayLoggerSubsystem::SetRemainingHP(float HP)
{
    CurrentPlay.RemainingHP = HP;
}

void UGameplayLoggerSubsystem::IncrementDeathCount()
{
    CurrentPlay.DeathCount++;
}




/** ✅ 레이스 로그 시작 (랩 타임 초기화) */
void UGameplayLoggerSubsystem::BeginRaceLogging()
{
    CurrentRace = {};
    CurrentRace.LapClearTimestamps.Add(GetTimestamp());

}

/** ✅ 랩 완료 시 타임스탬프 추가 및 랩 타임 계산 */
void UGameplayLoggerSubsystem::AddLapClearTimestamp()
{
    FString Now = GetTimestamp();
    CurrentRace.LapClearTimestamps.Add(Now);

    const int32 Count = CurrentRace.LapClearTimestamps.Num();
    if (Count >= 2)
    {
        FDateTime Prev, Curr;
        bool bPrevValid = FDateTime::Parse(CurrentRace.LapClearTimestamps[Count - 2], Prev);
        bool bCurrValid = FDateTime::Parse(CurrentRace.LapClearTimestamps[Count - 1], Curr);

        if (bPrevValid && bCurrValid)
        {
            FTimespan Diff = Curr - Prev;
            CurrentRace.LapTimes.Add(Diff.GetTotalSeconds());
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Lap timestamp parsing failed: %s, %s"),
                *CurrentRace.LapClearTimestamps[Count - 2],
                *CurrentRace.LapClearTimestamps[Count - 1]);
        }
    }
}

/** ✅ 레이스 결과 저장 */
void UGameplayLoggerSubsystem::SetRaceResultData(const FString& Result, float RemainingTime, float Duration)
{
    CurrentRace.RaceResult = Result;
    CurrentRace.RemainingTimeAtFinish = RemainingTime;
    CurrentRace.TotalRaceDuration = Duration;
}

/** ✅ 타임스탬프 문자열 생성 (현재 시각 기준) */
FString UGameplayLoggerSubsystem::GetTimestamp() const
{
    return FDateTime::Now().ToString(TEXT("%Y-%m-%d %H:%M:%S"));
}

/** ✅ 최종 CSV 저장 */
void UGameplayLoggerSubsystem::SaveCombinedLogToCSV()
{
    FDateTime Now = FDateTime::Now();

    FString DateFolder = Now.ToString(TEXT("%Y_%m_%d"));
    FString BaseDirectory = FPaths::Combine(FPlatformProcess::UserDir(), TEXT("D_M_J_Logs/"));
    FString Directory = FPaths::Combine(BaseDirectory, DateFolder + TEXT("/"));

    IFileManager::Get().MakeDirectory(*Directory, true);

    FString TimePart = Now.ToString(TEXT("%H%M%S"));
    FString FileName = FString::Printf(TEXT("GameLog_%s_%s.csv"), *TimePart, *CachedPlayMode);
    FString FilePath = Directory + FileName;

    FString Output;

    // ✅ CSV 헤더 (슬로우패드 항목 추가됨)
    Output += "TrackName,PlayCount,PlayMode,"
        "LaserTime,TotalChargeShotHoldingTime,ChargeShotCount,TotalDamage,"
        "DriftCount,HandBrakeCount,"
        "ThrottleHoldTime,RearGearHoldTime,SteeringHoldTime,"
        "AverageSpeed,MaxSpeed,AICarKillCount,RespawnCount,SlowPadTriggerCount,PlayerAICollisionCount,RemainingHP,DeathCount,"
        "RaceResult,RemainingTime,TotalDuration,"
        "LapTimes,LapTimestamps\n";


    // ✅ Lap 데이터 변환
    FString LapTimesStr = FString::JoinBy(CurrentRace.LapTimes, TEXT(";"), [](float Time)
        {
            return FString::Printf(TEXT("%.2f"), Time);
        });

    FString LapTimestampsStr = FString::Join(CurrentRace.LapClearTimestamps, TEXT(";"));

    // ✅ 데이터 라인 (슬로우패드 값 추가됨)
    Output += FString::Printf(TEXT("%s,%d,%s,"
        "%.2f,%.2f,%d,%.2f,"
        "%d,%d,"
        "%.2f,%.2f,%.2f,"
        "%.2f,%.2f,%d,%d,%d,%d,%.2f,%d,"
        "%s,%.2f,%.2f,"
        "%s,%s\n"),


        * CurrentPlay.TrackName,
        CurrentPlay.PlayCount,
        * CurrentPlay.PlayMode,

        CurrentPlay.TotalLaserTime,
        CurrentPlay.TotalChargeShotHoldingTime,
        CurrentPlay.ChargeShotCount,
        CurrentPlay.TotalDamage,

        CurrentPlay.DriftCount,
        CurrentPlay.HandBrakeCount,

        CurrentPlay.TotalThrottleHoldTime,
        CurrentPlay.TotalBrakeHoldTime,
        CurrentPlay.TotalSteeringHoldTime,

        CurrentPlay.AverageSpeed,
        CurrentPlay.MaxSpeed,
        CurrentPlay.AICarKillCount,
        CurrentPlay.RespawnCount,
        CurrentPlay.SlowPadTriggerCount,
        CurrentPlay.PlayerAICollisionCount, 
        CurrentPlay.RemainingHP,
        CurrentPlay.DeathCount,

        * CurrentRace.RaceResult,
        CurrentRace.RemainingTimeAtFinish,
        CurrentRace.TotalRaceDuration,

        * LapTimesStr,
        * LapTimestampsStr

    );

    // ✅ 파일 저장
    bool bSuccess = FFileHelper::SaveStringToFile(Output, *FilePath);

    if (bSuccess)
    {
        UE_LOG(LogTemp, Log, TEXT("✅ Gameplay log saved to: %s"), *FilePath);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("🚨 Failed to save gameplay log at: %s"), *FilePath);
    }
}


/** ✅ 외부 호출용 저장 함수 */
void UGameplayLoggerSubsystem::SaveAllGameplayData()
{
    SaveCombinedLogToCSV();
}