#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "THRRTypes.h"
#include "THRRGameInstance.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMemoryStateChanged, EMemoryState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnZoneChanged, ETHRRZoneId, NewZone);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemCollected, FName, ItemId);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFacilityPowerChanged, bool, bPowerRestored);

UCLASS()
class THRR_CORE_API UTHRRGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "THRR|State")
	void SetMemoryState(EMemoryState NewState);

	UFUNCTION(BlueprintPure, Category = "THRR|State")
	EMemoryState GetMemoryState() const { return CurrentMemoryState; }

	UFUNCTION(BlueprintCallable, Category = "THRR|State")
	void SetCurrentZone(ETHRRZoneId NewZone);

	UFUNCTION(BlueprintPure, Category = "THRR|State")
	ETHRRZoneId GetCurrentZone() const { return CurrentZone; }

	UFUNCTION(BlueprintCallable, Category = "THRR|Inventory")
	void CollectKey(FName KeyId);

	UFUNCTION(BlueprintPure, Category = "THRR|Inventory")
	bool HasKey(FName KeyId) const;

	UFUNCTION(BlueprintCallable, Category = "THRR|Inventory")
	void CollectFuse(FName FuseId);

	UFUNCTION(BlueprintPure, Category = "THRR|Inventory")
	bool HasFuse(FName FuseId) const;

	UFUNCTION(BlueprintPure, Category = "THRR|Inventory")
	int32 GetCollectedFuseCount() const { return CollectedFuses.Num(); }

	UFUNCTION(BlueprintCallable, Category = "THRR|Narrative")
	void CollectTape(FName TapeId);

	UFUNCTION(BlueprintPure, Category = "THRR|Narrative")
	bool HasTape(FName TapeId) const;

	UFUNCTION(BlueprintCallable, Category = "THRR|Narrative")
	void RegisterClue(const FTHRRClueRecord& Clue);

	UFUNCTION(BlueprintPure, Category = "THRR|Narrative")
	bool HasClue(FName ClueId) const;

	UFUNCTION(BlueprintCallable, Category = "THRR|Facility")
	void SetFacilityPowerRestored(bool bRestored);

	UFUNCTION(BlueprintPure, Category = "THRR|Facility")
	bool IsFacilityPowerRestored() const { return bFacilityPowerRestored; }

	UPROPERTY(BlueprintAssignable, Category = "THRR|Events")
	FOnMemoryStateChanged OnMemoryStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "THRR|Events")
	FOnZoneChanged OnZoneChanged;

	UPROPERTY(BlueprintAssignable, Category = "THRR|Events")
	FOnItemCollected OnKeyCollected;

	UPROPERTY(BlueprintAssignable, Category = "THRR|Events")
	FOnItemCollected OnTapeCollected;

	UPROPERTY(BlueprintAssignable, Category = "THRR|Events")
	FOnFacilityPowerChanged OnFacilityPowerChanged;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "THRR|State")
	EMemoryState CurrentMemoryState = EMemoryState::Baseline;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "THRR|State")
	ETHRRZoneId CurrentZone = ETHRRZoneId::VeyraForest;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "THRR|Facility")
	bool bFacilityPowerRestored = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "THRR|Inventory")
	TSet<FName> CollectedKeys;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "THRR|Inventory")
	TSet<FName> CollectedFuses;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "THRR|Narrative")
	TSet<FName> CollectedTapes;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "THRR|Narrative")
	TMap<FName, FTHRRClueRecord> DiscoveredClues;
};
