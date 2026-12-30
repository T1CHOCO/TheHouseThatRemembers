#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "THRRPlayerCharacter.generated.h"

class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UTHRRFlashlightComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFocusedPromptChanged, FText, PromptText);

/**
 * First-person psychological horror player character (180 cm capsule, 165 cm eye height).
 * Uses Enhanced Input for movement, look, sprint, crouch, flashlight, and interaction.
 */
UCLASS()
class THRR_INTERACTION_API ATHRRPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ATHRRPlayerCharacter();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "THRR|Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "THRR|Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "THRR|Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "THRR|Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "THRR|Input")
	TObjectPtr<UInputAction> CrouchAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "THRR|Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "THRR|Input")
	TObjectPtr<UInputAction> FlashlightAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Movement")
	float WalkSpeed = 240.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Movement")
	float SprintSpeed = 420.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Interaction")
	float InteractionDistance = 260.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "THRR|Interaction")
	TEnumAsByte<ECollisionChannel> InteractionTraceChannel = ECC_Visibility;

	UPROPERTY(BlueprintAssignable, Category = "THRR|Interaction")
	FOnFocusedPromptChanged OnFocusedPromptChanged;

	UFUNCTION(BlueprintPure, Category = "THRR|Components")
	UCameraComponent* GetFirstPersonCamera() const { return FirstPersonCamera; }

	UFUNCTION(BlueprintPure, Category = "THRR|Components")
	UTHRRFlashlightComponent* GetFlashlight() const { return Flashlight; }

protected:
	virtual void BeginPlay() override;
	virtual void PawnClientRestart() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UTHRRFlashlightComponent> Flashlight;

private:
	void EnsureInputMappingContext();
	void UpdateMovementSpeed();
	void HandleMove(const FInputActionValue& Value);
	void HandleLook(const FInputActionValue& Value);
	void HandleSprintStarted();
	void HandleSprintCompleted();
	void HandleCrouchToggle();
	void HandleInteract();
	void HandleFlashlightToggle();

	void UpdateInteractionFocus();

	TWeakObjectPtr<UObject> FocusedInteractable;
	FText LastPrompt;
	bool bWantsToSprint = false;
};
