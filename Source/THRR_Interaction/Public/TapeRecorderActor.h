#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TapeRecorderActor.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UAudioComponent;
class UInteractableComponent;
class USoundBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTapePlaybackEvent, FName, TapeId);

/**
 * Interactive analog reel-to-reel tape machine for House 17's Hidden Study,
 * the Underground Research Facility, and The Final Memory Room.
 */
UCLASS()
class THRR_INTERACTION_API ATapeRecorderActor : public AActor
{
	GENERATED_BODY()

public:
	ATapeRecorderActor();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Tape")
	FName ExpectedTapeId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Tape")
	TObjectPtr<USoundBase> RecordingAudio;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Tape")
	float ReelSpinDegPerSec = 110.0f;

	/** Local axis around which tape reels spin (Z for flat decks, X/Y for vertical rack decks). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Tape")
	FVector ReelSpinAxis = FVector::UpVector;

	UPROPERTY(BlueprintAssignable, Category = "THRR|Tape")
	FOnTapePlaybackEvent OnTapeStarted;

	UPROPERTY(BlueprintAssignable, Category = "THRR|Tape")
	FOnTapePlaybackEvent OnTapeCompleted;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> DeckBodyMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> LeftReelMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> RightReelMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UAudioComponent> TapeAudioComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UInteractableComponent> Interactable;

	UFUNCTION()
	void HandleInteracted(AActor* Interactor);

	UFUNCTION()
	void HandleAudioFinished();

private:
	bool bIsPlaying = false;
};
