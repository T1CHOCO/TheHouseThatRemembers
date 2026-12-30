#include "THRRWorldStateSubsystem.h"
#include "Kismet/KismetMaterialLibrary.h"
#include "Materials/MaterialParameterCollection.h"
#include "THRR_Core.h"

const FName UTHRRWorldStateSubsystem::ParamWindIntensity(TEXT("WindIntensity"));
const FName UTHRRWorldStateSubsystem::ParamRainIntensity(TEXT("RainIntensity"));
const FName UTHRRWorldStateSubsystem::ParamSurfaceWetness(TEXT("SurfaceWetness"));
const FName UTHRRWorldStateSubsystem::ParamMemoryCorruption(TEXT("MemoryCorruption"));

void UTHRRWorldStateSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	static const TCHAR* DefaultCollectionPath = TEXT("/Game/Veyra/Materials/MPC_WorldState.MPC_WorldState");
	WorldStateCollection = LoadObject<UMaterialParameterCollection>(nullptr, DefaultCollectionPath);
	if (!WorldStateCollection)
	{
		UE_LOG(LogTHRR, Verbose, TEXT("MPC_WorldState not found yet at %s (run Scripts/setup_project_structure.py in UE5 Editor)."), DefaultCollectionPath);
	}
}

void UTHRRWorldStateSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!WorldStateCollection)
	{
		return;
	}

	const bool bChanged =
		!FMath::IsNearlyEqual(CurrentWind, TargetWind) ||
		!FMath::IsNearlyEqual(CurrentRain, TargetRain) ||
		!FMath::IsNearlyEqual(CurrentWetness, TargetWetness) ||
		!FMath::IsNearlyEqual(CurrentCorruption, TargetCorruption);

	if (!bChanged)
	{
		return;
	}

	CurrentWind = FMath::FInterpTo(CurrentWind, TargetWind, DeltaTime, BlendSpeed);
	CurrentRain = FMath::FInterpTo(CurrentRain, TargetRain, DeltaTime, BlendSpeed);
	CurrentWetness = FMath::FInterpTo(CurrentWetness, TargetWetness, DeltaTime, BlendSpeed);
	CurrentCorruption = FMath::FInterpTo(CurrentCorruption, TargetCorruption, DeltaTime, BlendSpeed);

	PushParameters();
}

TStatId UTHRRWorldStateSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UTHRRWorldStateSubsystem, STATGROUP_Tickables);
}

bool UTHRRWorldStateSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void UTHRRWorldStateSubsystem::SetWorldStateCollection(UMaterialParameterCollection* InCollection)
{
	WorldStateCollection = InCollection;
	PushParameters();
}

void UTHRRWorldStateSubsystem::SetTargetWeather(float Wind, float Rain, float Wetness)
{
	TargetWind = FMath::Clamp(Wind, 0.0f, 1.0f);
	TargetRain = FMath::Clamp(Rain, 0.0f, 1.0f);
	TargetWetness = FMath::Clamp(Wetness, 0.0f, 1.0f);
}

void UTHRRWorldStateSubsystem::SetTargetMemoryCorruption(float Corruption)
{
	TargetCorruption = FMath::Clamp(Corruption, 0.0f, 1.0f);
}

void UTHRRWorldStateSubsystem::SnapToTargets()
{
	CurrentWind = TargetWind;
	CurrentRain = TargetRain;
	CurrentWetness = TargetWetness;
	CurrentCorruption = TargetCorruption;
	PushParameters();
}

void UTHRRWorldStateSubsystem::PushParameters() const
{
	if (!WorldStateCollection || !GetWorld())
	{
		return;
	}

	UKismetMaterialLibrary::SetScalarParameterValue(GetWorld(), WorldStateCollection, ParamWindIntensity, CurrentWind);
	UKismetMaterialLibrary::SetScalarParameterValue(GetWorld(), WorldStateCollection, ParamRainIntensity, CurrentRain);
	UKismetMaterialLibrary::SetScalarParameterValue(GetWorld(), WorldStateCollection, ParamSurfaceWetness, CurrentWetness);
	UKismetMaterialLibrary::SetScalarParameterValue(GetWorld(), WorldStateCollection, ParamMemoryCorruption, CurrentCorruption);
}
