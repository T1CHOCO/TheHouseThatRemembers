#pragma once

#include "CoreMinimal.h"
#include "THRRTypes.generated.h"

UENUM(BlueprintType)
enum class EMemoryState : uint8
{
	Baseline   UMETA(DisplayName = "Baseline (1978)"),
	Corrupted  UMETA(DisplayName = "Corrupted (1994)"),
	Echo       UMETA(DisplayName = "Echo (2007)"),
	Convergent UMETA(DisplayName = "Convergent (Final)")
};

UENUM(BlueprintType)
enum class ETHRRZoneId : uint8
{
	VeyraForest       UMETA(DisplayName = "Veyra Forest"),
	House17Exterior   UMETA(DisplayName = "House 17 Exterior"),
	House17Ground     UMETA(DisplayName = "House 17 Ground Floor"),
	House17Upper      UMETA(DisplayName = "House 17 Upper Floor"),
	HiddenResearch    UMETA(DisplayName = "Hidden Research Room"),
	Basement          UMETA(DisplayName = "House 17 Basement"),
	Facility          UMETA(DisplayName = "Underground Research Facility"),
	FinalMemoryRoom   UMETA(DisplayName = "The Final Memory Room")
};

USTRUCT(BlueprintType)
struct THRR_CORE_API FTHRRClueRecord
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narrative")
	FName ClueId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narrative")
	FText DisplayTitle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narrative")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narrative")
	FName RecordedDateLabel = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Narrative")
	EMemoryState AssociatedState = EMemoryState::Baseline;
};
