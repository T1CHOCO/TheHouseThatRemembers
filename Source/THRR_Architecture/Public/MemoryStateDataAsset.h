#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "THRRTypes.h"
#include "MemoryStateDataAsset.generated.h"

class USoundBase;

/**
 * Defines lighting, weather, corruption, and modular bay configuration
 * for a single Memory State (Baseline 1978, Corrupted 1994, Echo 2007, Convergent).
 */
UCLASS(BlueprintType)
class THRR_ARCHITECTURE_API UMemoryStateDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Memory State")
	EMemoryState State = EMemoryState::Baseline;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Memory State")
	FName EraLabel = TEXT("1978");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Memory State", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float MemoryCorruption = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weather", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float WindIntensity = 0.55f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weather", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float RainIntensity = 0.45f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weather", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float SurfaceWetness = 0.80f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lighting")
	FLinearColor PrimaryKeyTint = FLinearColor(1.0f, 0.82f, 0.62f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lighting")
	float LightingIntensityScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Audio")
	TSoftObjectPtr<USoundBase> AmbientBedSound;

	/** Modular bay IDs that should be active under this state. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Architecture")
	TArray<FName> ActiveBayIds;
};
