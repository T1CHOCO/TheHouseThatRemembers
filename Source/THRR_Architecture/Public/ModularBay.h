#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "THRRTypes.h"
#include "ModularBay.generated.h"

class USceneComponent;
class ULightComponent;
class UAudioComponent;

/**
 * Anchor actor placed on the strict 400 cm modular grid for House 17's
 * Impossible Architecture system. Holds swappable dressing geometry,
 * lights, and audio without visibly teleporting the player.
 */
UCLASS()
class THRR_ARCHITECTURE_API AModularBay : public AActor
{
	GENERATED_BODY()

public:
	AModularBay();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "THRR|Architecture")
	FName BayId = NAME_None;

	/** Logical socket group sharing identical world position/rotation (400 cm grid). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "THRR|Architecture")
	FName SocketGroupId = NAME_None;

	/** Memory states in which this bay variant is active. Empty means always active. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "THRR|Architecture")
	TArray<EMemoryState> ValidStates;

	/** Optional streaming sublevel name toggled alongside actor visibility. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "THRR|Architecture")
	FName LinkedStreamingLevelName = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "THRR|Architecture")
	bool bStartActive = true;

	UFUNCTION(BlueprintCallable, Category = "THRR|Architecture")
	void SetBayActive(bool bActive);

	UFUNCTION(BlueprintPure, Category = "THRR|Architecture")
	bool IsBayActive() const { return bIsActive; }

	UFUNCTION(BlueprintPure, Category = "THRR|Architecture")
	bool IsValidForState(EMemoryState State) const;

	UFUNCTION(BlueprintPure, Category = "THRR|Architecture")
	bool IsAnyAttachedMeshRecentlyRendered(float ToleranceSeconds = 0.25f) const;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> BayRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "THRR|Architecture")
	bool bIsActive = true;
};
