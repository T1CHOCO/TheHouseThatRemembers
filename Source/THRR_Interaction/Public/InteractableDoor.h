#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableDoor.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UInteractableComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDoorFullyClosed);

/**
 * Interactive hinged door aligned with House 17 and Facility metrics.
 * Emits OnDoorFullyClosed so ADoorPortalTrigger can swap occluded bays cleanly.
 */
UCLASS()
class THRR_INTERACTION_API AInteractableDoor : public AActor
{
	GENERATED_BODY()

public:
	AInteractableDoor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Door")
	float OpenAngleDegrees = 95.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Door")
	float SwingSpeed = 4.5f;

	UFUNCTION(BlueprintPure, Category = "THRR|Door")
	bool IsOpen() const { return bIsOpen; }

	UFUNCTION(BlueprintPure, Category = "THRR|Door")
	bool IsFullyClosed() const { return !bIsOpen && FMath::IsNearlyEqual(CurrentYaw, ClosedYaw, 0.5f); }

	UPROPERTY(BlueprintAssignable, Category = "THRR|Door")
	FOnDoorFullyClosed OnDoorFullyClosed;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> FrameMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> HingePivot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> DoorLeafMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UInteractableComponent> Interactable;

	UFUNCTION()
	void HandleInteracted(AActor* Interactor);

private:
	float ClosedYaw = 0.0f;
	float CurrentYaw = 0.0f;
	bool bIsOpen = false;
	bool bBroadcastedClosed = true;
};
