#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractableInterface.h"
#include "THRRTypes.h"
#include "InteractableComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTHRRInteracted, AActor*, Interactor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTHRRInteractionDenied, FText, Reason);

/**
 * Reusable interaction component for doors, drawers, notes, photos,
 * keys, fuses, switches, breakers, and tape reels.
 */
UCLASS(ClassGroup = (THRR), meta = (BlueprintSpawnableComponent))
class THRR_INTERACTION_API UInteractableComponent : public UActorComponent, public IInteractableInterface
{
	GENERATED_BODY()

public:
	UInteractableComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Interaction")
	FText PromptText = FText::FromString(TEXT("Interact"));

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Interaction")
	FText LockedText = FText::FromString(TEXT("Locked"));

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Interaction")
	FName RequiredKeyId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Interaction")
	FName RequiredTapeId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Interaction")
	FText MissingTapeText = FText::FromString(TEXT("Missing tape reel"));

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Interaction")
	bool bSingleUse = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Interaction|Pickup")
	FName GrantKeyId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Interaction|Pickup")
	FName GrantFuseId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Interaction|Pickup")
	FName GrantTapeId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Interaction|Narrative")
	FTHRRClueRecord OptionalClue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Interaction|Pickup")
	bool bDestroyOwnerAfterUse = false;

	UPROPERTY(BlueprintAssignable, Category = "THRR|Interaction")
	FOnTHRRInteracted OnInteracted;

	UPROPERTY(BlueprintAssignable, Category = "THRR|Interaction")
	FOnTHRRInteractionDenied OnInteractionDenied;

	virtual FText GetInteractionPrompt_Implementation() const override;
	virtual bool CanInteract_Implementation(AActor* Interactor) const override;
	virtual void Interact_Implementation(AActor* Interactor) override;

private:
	bool bConsumed = false;
};
