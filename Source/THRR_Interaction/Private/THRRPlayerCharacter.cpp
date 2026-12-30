#include "THRRPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "InteractableInterface.h"
#include "THRRFlashlightComponent.h"

ATHRRPlayerCharacter::ATHRRPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Metric capsule aligned with Docs/03_Level_Layout.md (180 cm tall, 34 cm radius).
	GetCapsuleComponent()->InitCapsuleSize(34.0f, 90.0f);

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	// Eye height ~165 cm above capsule base (-90 + 165 = +75).
	FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 75.0f));
	FirstPersonCamera->bUsePawnControlRotation = true;

	Flashlight = CreateDefaultSubobject<UTHRRFlashlightComponent>(TEXT("Flashlight"));
	Flashlight->SetupAttachment(FirstPersonCamera);
	Flashlight->SetRelativeLocation(FVector(18.0f, 12.0f, -10.0f));

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->MaxWalkSpeed = WalkSpeed;
		MoveComp->MaxStepHeight = 45.0f;
		MoveComp->SetWalkableFloorAngle(32.0f);
		MoveComp->NavAgentProps.bCanCrouch = true;
	}
}

void ATHRRPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	EnsureInputMappingContext();
}

void ATHRRPlayerCharacter::PawnClientRestart()
{
	Super::PawnClientRestart();
	EnsureInputMappingContext();
}

void ATHRRPlayerCharacter::EnsureInputMappingContext()
{
	if (!DefaultMappingContext)
	{
		return;
	}

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (!InputSubsystem->HasMappingContext(DefaultMappingContext))
			{
				InputSubsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void ATHRRPlayerCharacter::UpdateMovementSpeed()
{
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->MaxWalkSpeed = (!bIsCrouched && bWantsToSprint) ? SprintSpeed : WalkSpeed;
	}
}

void ATHRRPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	UpdateInteractionFocus();
}

void ATHRRPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EIC)
	{
		return;
	}

	if (MoveAction)
	{
		EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATHRRPlayerCharacter::HandleMove);
	}
	if (LookAction)
	{
		EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &ATHRRPlayerCharacter::HandleLook);
	}
	if (SprintAction)
	{
		EIC->BindAction(SprintAction, ETriggerEvent::Started, this, &ATHRRPlayerCharacter::HandleSprintStarted);
		EIC->BindAction(SprintAction, ETriggerEvent::Completed, this, &ATHRRPlayerCharacter::HandleSprintCompleted);
	}
	if (CrouchAction)
	{
		EIC->BindAction(CrouchAction, ETriggerEvent::Started, this, &ATHRRPlayerCharacter::HandleCrouchToggle);
	}
	if (InteractAction)
	{
		EIC->BindAction(InteractAction, ETriggerEvent::Started, this, &ATHRRPlayerCharacter::HandleInteract);
	}
	if (FlashlightAction)
	{
		EIC->BindAction(FlashlightAction, ETriggerEvent::Started, this, &ATHRRPlayerCharacter::HandleFlashlightToggle);
	}
}

void ATHRRPlayerCharacter::HandleMove(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	if (Controller)
	{
		AddMovementInput(GetActorForwardVector(), Axis.Y);
		AddMovementInput(GetActorRightVector(), Axis.X);
	}
}

void ATHRRPlayerCharacter::HandleLook(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	if (Controller)
	{
		AddControllerYawInput(Axis.X);
		AddControllerPitchInput(Axis.Y);
	}
}

void ATHRRPlayerCharacter::HandleSprintStarted()
{
	bWantsToSprint = true;
	UpdateMovementSpeed();
}

void ATHRRPlayerCharacter::HandleSprintCompleted()
{
	bWantsToSprint = false;
	UpdateMovementSpeed();
}

void ATHRRPlayerCharacter::HandleCrouchToggle()
{
	if (bIsCrouched)
	{
		UnCrouch();
	}
	else
	{
		Crouch();
	}

	UpdateMovementSpeed();
}

void ATHRRPlayerCharacter::HandleInteract()
{
	if (UObject* Target = FocusedInteractable.Get())
	{
		if (IInteractableInterface::Execute_CanInteract(Target, this))
		{
			IInteractableInterface::Execute_Interact(Target, this);
		}
	}
}

void ATHRRPlayerCharacter::HandleFlashlightToggle()
{
	if (Flashlight)
	{
		Flashlight->ToggleFlashlight();
	}
}

void ATHRRPlayerCharacter::UpdateInteractionFocus()
{
	if (!FirstPersonCamera || !GetWorld())
	{
		return;
	}

	const FVector Start = FirstPersonCamera->GetComponentLocation();
	const FVector End = Start + FirstPersonCamera->GetForwardVector() * InteractionDistance;

	FCollisionQueryParams Params(SCENE_QUERY_STAT(InteractTrace), false, this);
	FHitResult Hit;
	UObject* FoundTarget = nullptr;
	FText NewPrompt;

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, InteractionTraceChannel, Params))
	{
		if (AActor* HitActor = Hit.GetActor())
		{
			if (HitActor->GetClass()->ImplementsInterface(UInteractableInterface::StaticClass()))
			{
				FoundTarget = HitActor;
			}
			else
			{
				for (UActorComponent* Comp : HitActor->GetComponents())
				{
					if (Comp && Comp->GetClass()->ImplementsInterface(UInteractableInterface::StaticClass()))
					{
						FoundTarget = Comp;
						break;
					}
				}
			}
		}
	}

	if (FoundTarget && IInteractableInterface::Execute_CanInteract(FoundTarget, this))
	{
		NewPrompt = IInteractableInterface::Execute_GetInteractionPrompt(FoundTarget);
	}
	else
	{
		FoundTarget = nullptr;
	}

	FocusedInteractable = FoundTarget;
	if (!NewPrompt.EqualTo(LastPrompt))
	{
		LastPrompt = NewPrompt;
		OnFocusedPromptChanged.Broadcast(LastPrompt);
	}
}
