#include "InteractableDoor.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "InteractableComponent.h"

AInteractableDoor::AInteractableDoor()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	FrameMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FrameMesh"));
	FrameMesh->SetupAttachment(Root);

	HingePivot = CreateDefaultSubobject<USceneComponent>(TEXT("HingePivot"));
	HingePivot->SetupAttachment(Root);

	DoorLeafMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorLeafMesh"));
	DoorLeafMesh->SetupAttachment(HingePivot);

	Interactable = CreateDefaultSubobject<UInteractableComponent>(TEXT("Interactable"));
	Interactable->PromptText = FText::FromString(TEXT("Open / Close Door"));
}

void AInteractableDoor::BeginPlay()
{
	Super::BeginPlay();

	ClosedYaw = HingePivot->GetRelativeRotation().Yaw;
	CurrentYaw = ClosedYaw;
	Interactable->OnInteracted.AddDynamic(this, &AInteractableDoor::HandleInteracted);
}

void AInteractableDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const float TargetYaw = bIsOpen ? (ClosedYaw + OpenAngleDegrees) : ClosedYaw;
	if (!FMath::IsNearlyEqual(CurrentYaw, TargetYaw, 0.1f))
	{
		CurrentYaw = FMath::FInterpTo(CurrentYaw, TargetYaw, DeltaTime, SwingSpeed);
		FRotator Rot = HingePivot->GetRelativeRotation();
		Rot.Yaw = CurrentYaw;
		HingePivot->SetRelativeRotation(Rot);
	}
	else if (!bIsOpen && !bBroadcastedClosed)
	{
		CurrentYaw = ClosedYaw;
		bBroadcastedClosed = true;
		OnDoorFullyClosed.Broadcast();
	}
}

void AInteractableDoor::HandleInteracted(AActor* Interactor)
{
	bIsOpen = !bIsOpen;
	if (!bIsOpen)
	{
		bBroadcastedClosed = false;
	}
}
