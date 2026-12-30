#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "THRRTypes.h"
#include "ArchitectureShiftSubsystem.generated.h"

class AModularBay;
class UMemoryStateDataAsset;

USTRUCT(BlueprintType)
struct FTHRRPendingBaySwap
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Architecture")
	FName SocketGroupId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Architecture")
	EMemoryState TargetState = EMemoryState::Baseline;

	/** If true, bypasses frustum check (e.g. door confirmed closed). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Architecture")
	bool bGuaranteedOccluded = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBaySocketSwapped, FName, SocketGroupId, EMemoryState, NewState);

/**
 * Deterministic coordinator for House 17's impossible architecture.
 * Swaps modular bays on fixed grid sockets only when occluded.
 */
UCLASS()
class THRR_ARCHITECTURE_API UArchitectureShiftSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

	void RegisterBay(AModularBay* Bay);
	void UnregisterBay(AModularBay* Bay);

	UFUNCTION(BlueprintCallable, Category = "THRR|Architecture")
	void RegisterStateDataAsset(UMemoryStateDataAsset* StateAsset);

	/** Returns true if executed immediately, or false if queued until occluded. */
	UFUNCTION(BlueprintCallable, Category = "THRR|Architecture")
	bool RequestSocketSwap(FName SocketGroupId, EMemoryState TargetState, bool bGuaranteedOccluded = false);

	UFUNCTION(BlueprintCallable, Category = "THRR|Architecture")
	void ApplyGlobalMemoryState(EMemoryState NewState, bool bForceImmediate = false);

	UFUNCTION(BlueprintCallable, Category = "THRR|Architecture")
	void FlushPendingSwaps();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Architecture", meta = (ClampMin = "0.05", ClampMax = "2.0"))
	float FlushPollIntervalSeconds = 0.15f;

	UPROPERTY(BlueprintAssignable, Category = "THRR|Architecture")
	FOnBaySocketSwapped OnBaySocketSwapped;

private:
	bool CanSwapSocketSafely(FName SocketGroupId, bool bGuaranteedOccluded) const;
	void ExecuteSocketSwap(FName SocketGroupId, EMemoryState TargetState);
	void PushStateDataToEnvironment(EMemoryState State);

	UPROPERTY()
	TArray<TWeakObjectPtr<AModularBay>> RegisteredBays;

	UPROPERTY()
	TMap<EMemoryState, TObjectPtr<UMemoryStateDataAsset>> StateDataMap;

	UPROPERTY()
	TArray<FTHRRPendingBaySwap> PendingSwaps;

	float FlushAccumulator = 0.0f;
};
