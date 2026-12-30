#pragma once

#include "CoreMinimal.h"
#include "Components/SpotLightComponent.h"
#include "THRRFlashlightComponent.generated.h"

/**
 * Horror flashlight spotlight (~5600K, 750 lm default, IES-ready) with
 * subtle flicker hooks for anomaly zones.
 */
UCLASS(ClassGroup = (THRR), meta = (BlueprintSpawnableComponent))
class THRR_INTERACTION_API UTHRRFlashlightComponent : public USpotLightComponent
{
	GENERATED_BODY()

public:
	UTHRRFlashlightComponent();

	UFUNCTION(BlueprintCallable, Category = "THRR|Flashlight")
	void ToggleFlashlight();

	UFUNCTION(BlueprintCallable, Category = "THRR|Flashlight")
	void SetFlashlightEnabled(bool bEnabled);

	UFUNCTION(BlueprintPure, Category = "THRR|Flashlight")
	bool IsFlashlightEnabled() const { return bIsOn; }

	UFUNCTION(BlueprintCallable, Category = "THRR|Flashlight")
	void SetAnomalyFlickerStrength(float Strength);

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Flashlight")
	float NominalIntensityLumens = 750.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Flashlight", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float AnomalyFlickerStrength = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Flashlight")
	bool bStartOn = false;

private:
	bool bIsOn = false;
	float FlickerClock = 0.0f;
};
