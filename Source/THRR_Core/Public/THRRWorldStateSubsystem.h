#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "THRRWorldStateSubsystem.generated.h"

class UMaterialParameterCollection;

/**
 * Synchronizes global environment parameters in MPC_WorldState
 * (WindIntensity, RainIntensity, SurfaceWetness, MemoryCorruption).
 */
UCLASS()
class THRR_CORE_API UTHRRWorldStateSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

	UFUNCTION(BlueprintCallable, Category = "THRR|Environment")
	void SetWorldStateCollection(UMaterialParameterCollection* InCollection);

	UFUNCTION(BlueprintCallable, Category = "THRR|Environment")
	void SetTargetWeather(float Wind, float Rain, float Wetness);

	UFUNCTION(BlueprintCallable, Category = "THRR|Environment")
	void SetTargetMemoryCorruption(float Corruption);

	UFUNCTION(BlueprintCallable, Category = "THRR|Environment")
	void SnapToTargets();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Environment")
	float BlendSpeed = 0.75f;

private:
	void PushParameters() const;

	UPROPERTY()
	TObjectPtr<UMaterialParameterCollection> WorldStateCollection = nullptr;

	float CurrentWind = 0.55f;
	float TargetWind = 0.55f;

	float CurrentRain = 0.45f;
	float TargetRain = 0.45f;

	float CurrentWetness = 0.8f;
	float TargetWetness = 0.8f;

	float CurrentCorruption = 0.0f;
	float TargetCorruption = 0.0f;

	static const FName ParamWindIntensity;
	static const FName ParamRainIntensity;
	static const FName ParamSurfaceWetness;
	static const FName ParamMemoryCorruption;
};
