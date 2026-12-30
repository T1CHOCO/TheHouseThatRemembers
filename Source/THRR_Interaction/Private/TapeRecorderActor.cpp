#include "TapeRecorderActor.h"
#include "Components/AudioComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "InteractableComponent.h"
#include "THRRGameInstance.h"
#include "THRR_Core.h"

ATapeRecorderActor::ATapeRecorderActor()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	DeckBodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DeckBodyMesh"));
	DeckBodyMesh->SetupAttachment(Root);

	LeftReelMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftReelMesh"));
	LeftReelMesh->SetupAttachment(DeckBodyMesh);

	RightReelMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightReelMesh"));
	RightReelMesh->SetupAttachment(DeckBodyMesh);

	TapeAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("TapeAudioComponent"));
	TapeAudioComponent->SetupAttachment(DeckBodyMesh);
	TapeAudioComponent->bAutoActivate = false;

	Interactable = CreateDefaultSubobject<UInteractableComponent>(TEXT("Interactable"));
	Interactable->PromptText = FText::FromString(TEXT("Play Tape Recording"));
}

void ATapeRecorderActor::BeginPlay()
{
	Super::BeginPlay();

	// Enforce tape check inside InteractableComponent before bSingleUse can consume it.
	if (Interactable->RequiredTapeId.IsNone() && !ExpectedTapeId.IsNone())
	{
		Interactable->RequiredTapeId = ExpectedTapeId;
	}

	Interactable->OnInteracted.AddDynamic(this, &ATapeRecorderActor::HandleInteracted);
	TapeAudioComponent->OnAudioFinished.AddDynamic(this, &ATapeRecorderActor::HandleAudioFinished);
}

void ATapeRecorderActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsPlaying)
	{
		return;
	}

	const FVector SafeAxis = ReelSpinAxis.IsNearlyZero() ? FVector::UpVector : ReelSpinAxis.GetSafeNormal();
	const FQuat SpinDelta(SafeAxis, FMath::DegreesToRadians(ReelSpinDegPerSec * DeltaTime));
	LeftReelMesh->AddLocalRotation(SpinDelta);
	RightReelMesh->AddLocalRotation(SpinDelta);
}

void ATapeRecorderActor::HandleInteracted(AActor* Interactor)
{
	if (bIsPlaying)
	{
		TapeAudioComponent->Stop();
		bIsPlaying = false;
		return;
	}

	if (!RecordingAudio)
	{
		UE_LOG(LogTHRR, Warning, TEXT("TapeRecorderActor '%s' has no RecordingAudio assigned."), *GetName());
	}
	else
	{
		TapeAudioComponent->SetSound(RecordingAudio);
		TapeAudioComponent->Play();
	}

	bIsPlaying = true;
	OnTapeStarted.Broadcast(ExpectedTapeId);
}

void ATapeRecorderActor::HandleAudioFinished()
{
	bIsPlaying = false;
	OnTapeCompleted.Broadcast(ExpectedTapeId);
}
