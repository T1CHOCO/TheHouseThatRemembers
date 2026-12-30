#include "THRRFlashlightComponent.h"

UTHRRFlashlightComponent::UTHRRFlashlightComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	IntensityUnits = ELightUnits::Lumens;
	Intensity = NominalIntensityLumens;
	AttenuationRadius = 1800.0f;
	InnerConeAngle = 14.0f;
	OuterConeAngle = 32.0f;
	bUseTemperature = true;
	Temperature = 5600.0f;
	CastShadows = true;
	VolumetricScatteringIntensity = 1.6f;
}

void UTHRRFlashlightComponent::BeginPlay()
{
	Super::BeginPlay();
	Intensity = NominalIntensityLumens;
	SetFlashlightEnabled(bStartOn);
}

void UTHRRFlashlightComponent::ToggleFlashlight()
{
	SetFlashlightEnabled(!bIsOn);
}

void UTHRRFlashlightComponent::SetFlashlightEnabled(bool bEnabled)
{
	bIsOn = bEnabled;
	SetVisibility(bIsOn);
}

void UTHRRFlashlightComponent::SetAnomalyFlickerStrength(float Strength)
{
	AnomalyFlickerStrength = FMath::Clamp(Strength, 0.0f, 1.0f);
}

void UTHRRFlashlightComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bIsOn)
	{
		return;
	}

	if (AnomalyFlickerStrength <= KINDA_SMALL_NUMBER)
	{
		SetIntensity(NominalIntensityLumens);
		return;
	}

	FlickerClock += DeltaTime;
	const float Wave =
		0.5f * FMath::Sin(FlickerClock * 23.0f) +
		0.3f * FMath::Sin(FlickerClock * 51.7f) +
		0.2f * FMath::Sin(FlickerClock * 9.3f);
	const float Mod = FMath::Clamp(1.0f - AnomalyFlickerStrength * FMath::Max(0.0f, Wave), 0.1f, 1.0f);
	SetIntensity(NominalIntensityLumens * Mod);
}
