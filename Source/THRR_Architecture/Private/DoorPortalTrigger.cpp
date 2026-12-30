#include "DoorPortalTrigger.h"
#include "ArchitectureShiftSubsystem.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "THRRGameInstance.h"

ADoorPortalTrigger::ADoorPortalTrigger()
{
	PrimaryActorTick.bCanEverTick = false;

	TriggerVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerVolume"));
	TriggerVolume->SetBoxExtent(FVector(120.0f, 120.0f, 140.0f));
	TriggerVolume->SetCollisionProfileName(TEXT("Trigger"));
	RootComponent = TriggerVolume;
}

void ADoorPortalTrigger::BeginPlay()
{
	Super::BeginPlay();
	TriggerVolume->OnComponentBeginOverlap.AddDynamic(this, &ADoorPortalTrigger::HandleOverlap);
}

void ADoorPortalTrigger::NotifyPairedDoorClosed()
{
	if (bHasTriggered && bTriggerOnce)
	{
		return;
	}

	TryExecuteSwap(nullptr, true);
}

void ADoorPortalTrigger::HandleOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (bHasTriggered && bTriggerOnce)
	{
		return;
	}

	const APawn* Pawn = Cast<APawn>(OtherActor);
	if (!Pawn || !Pawn->IsPlayerControlled())
	{
		return;
	}

	TryExecuteSwap(OtherActor, false);
}

void ADoorPortalTrigger::TryExecuteSwap(const AActor* PlayerActor, bool bDoorClosed)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	if (!RequiredClueId.IsNone())
	{
		if (const UTHRRGameInstance* GI = World->GetGameInstance<UTHRRGameInstance>())
		{
			if (!GI->HasClue(RequiredClueId))
			{
				return;
			}
		}
	}

	bool bGuaranteedOccluded = bDoorClosed;
	if (!bGuaranteedOccluded && PlayerActor)
	{
		FVector ViewForward = PlayerActor->GetActorForwardVector().GetSafeNormal();
		if (const APawn* Pawn = Cast<APawn>(PlayerActor))
		{
			if (const APlayerController* PC = Cast<APlayerController>(Pawn->GetController()))
			{
				ViewForward = PC->GetControlRotation().Vector().GetSafeNormal();
			}
		}

		const FVector PortalForward = GetActorForwardVector().GetSafeNormal();
		const float Dot = FVector::DotProduct(ViewForward, PortalForward);
		const float CosThreshold = FMath::Cos(FMath::DegreesToRadians(RequiredTurnAwayAngleDeg));
		bGuaranteedOccluded = (Dot <= CosThreshold);
	}

	if (UArchitectureShiftSubsystem* ShiftSub = World->GetSubsystem<UArchitectureShiftSubsystem>())
	{
		ShiftSub->RequestSocketSwap(TargetSocketGroupId, TargetMemoryState, bGuaranteedOccluded);
		// RequestSocketSwap executes immediately when occluded or queues safely for auto-flush.
		if (!TargetSocketGroupId.IsNone())
		{
			bHasTriggered = true;
		}
	}
}
