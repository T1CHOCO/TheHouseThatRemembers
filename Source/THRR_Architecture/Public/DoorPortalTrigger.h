#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "THRRTypes.h"
#include "DoorPortalTrigger.generated.h"

class UBoxComponent;

/**
 * Trigger volume used at doorway L-bends and thresholds to request
 * occluded modular bay swaps only when the player cannot see the target seam.
 */
UCLASS()
class THRR_ARCHITECTURE_API ADoorPortalTrigger : public AActor
{
	GENERATED_BODY()

public:
	ADoorPortalTrigger();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "THRR|Portal")
	FName TargetSocketGroupId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "THRR|Portal")
	EMemoryState TargetMemoryState = EMemoryState::Corrupted;

	/** Optional clue ID required before this anomaly arms. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "THRR|Portal")
	FName RequiredClueId = NAME_None;

	/** Minimum angle away from portal forward vector when checking occlusion. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "THRR|Portal", meta = (ClampMin = "45.0", ClampMax = "175.0"))
	float RequiredTurnAwayAngleDeg = 110.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "THRR|Portal")
	bool bTriggerOnce = true;

	UFUNCTION(BlueprintCallable, Category = "THRR|Portal")
	void NotifyPairedDoorClosed();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UBoxComponent> TriggerVolume;

	UFUNCTION()
	void HandleOverlap(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

private:
	void TryExecuteSwap(const AActor* PlayerActor, bool bDoorClosed);

	bool bHasTriggered = false;
};
