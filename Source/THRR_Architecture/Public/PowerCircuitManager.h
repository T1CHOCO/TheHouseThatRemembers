#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PowerCircuitManager.generated.h"

class ULightComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLightBankRestored, int32, BankIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFacilityPowerSequenceComplete);

/**
 * Coordinates the Underground Research Facility power restoration sequence:
 * 3 fuses required -> main breaker thrown -> staggered ballast startup
 * shifting Emergency Red lights to harsh Industrial Fluorescent lights.
 */
UCLASS()
class THRR_ARCHITECTURE_API APowerCircuitManager : public AActor
{
	GENERATED_BODY()

public:
	APowerCircuitManager();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "THRR|Power")
	int32 RequiredFuseCount = 3;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "THRR|Power")
	float BankStartupIntervalSeconds = 0.45f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Power")
	TArray<TObjectPtr<AActor>> EmergencyRedLightActors;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Power")
	TArray<TObjectPtr<AActor>> FluorescentBankActors;

	UFUNCTION(BlueprintCallable, Category = "THRR|Power")
	bool TryInsertFuse();

	UFUNCTION(BlueprintCallable, Category = "THRR|Power")
	bool TryRestorePower();

	UFUNCTION(BlueprintPure, Category = "THRR|Power")
	int32 GetInstalledFuseCount() const { return InstalledFuses; }

	UFUNCTION(BlueprintPure, Category = "THRR|Power")
	bool IsPowerRestored() const { return bPowerRestored; }

	UPROPERTY(BlueprintAssignable, Category = "THRR|Power")
	FOnLightBankRestored OnLightBankRestored;

	UPROPERTY(BlueprintAssignable, Category = "THRR|Power")
	FOnFacilityPowerSequenceComplete OnPowerSequenceComplete;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	void SetActorLightsVisible(AActor* TargetActor, bool bVisible) const;
	void StepRestoreNextBank();

	int32 InstalledFuses = 0;
	int32 NextBankIndex = 0;
	bool bPowerRestored = false;
	FTimerHandle BankStartupTimer;
};
