#include "ModularBay.h"
#include "ArchitectureShiftSubsystem.h"
#include "Components/AudioComponent.h"
#include "Components/LightComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/LevelStreaming.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

AModularBay::AModularBay()
{
	PrimaryActorTick.bCanEverTick = false;

	BayRoot = CreateDefaultSubobject<USceneComponent>(TEXT("BayRoot"));
	RootComponent = BayRoot;
}

void AModularBay::BeginPlay()
{
	Super::BeginPlay();

	SetBayActive(bStartActive);

	if (UWorld* World = GetWorld())
	{
		if (UArchitectureShiftSubsystem* ShiftSubsystem = World->GetSubsystem<UArchitectureShiftSubsystem>())
		{
			ShiftSubsystem->RegisterBay(this);
		}
	}
}

void AModularBay::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		if (UArchitectureShiftSubsystem* ShiftSubsystem = World->GetSubsystem<UArchitectureShiftSubsystem>())
		{
			ShiftSubsystem->UnregisterBay(this);
		}
	}

	Super::EndPlay(EndPlayReason);
}

void AModularBay::SetBayActive(bool bActive)
{
	bIsActive = bActive;
	SetActorHiddenInGame(!bActive);
	SetActorEnableCollision(bActive);

	TInlineComponentArray<ULightComponent*> Lights;
	GetComponents(Lights);
	for (ULightComponent* Light : Lights)
	{
		Light->SetVisibility(bActive);
	}

	TInlineComponentArray<UAudioComponent*> AudioComponents;
	GetComponents(AudioComponents);
	for (UAudioComponent* Audio : AudioComponents)
	{
		if (bActive)
		{
			if (!Audio->IsPlaying())
			{
				Audio->Play();
			}
		}
		else
		{
			Audio->Stop();
		}
	}

	if (!LinkedStreamingLevelName.IsNone() && GetWorld())
	{
		if (ULevelStreaming* StreamingLevel = UGameplayStatics::GetStreamingLevel(GetWorld(), LinkedStreamingLevelName))
		{
			StreamingLevel->SetShouldBeVisible(bActive);
			if (bActive)
			{
				StreamingLevel->SetShouldBeLoaded(true);
			}
		}
	}
}

bool AModularBay::IsValidForState(EMemoryState State) const
{
	return ValidStates.Num() == 0 || ValidStates.Contains(State);
}

bool AModularBay::IsAnyAttachedMeshRecentlyRendered(float ToleranceSeconds) const
{
	TInlineComponentArray<UPrimitiveComponent*> Primitives;
	GetComponents(Primitives);

	for (const UPrimitiveComponent* Prim : Primitives)
	{
		if (Prim && Prim->IsVisible() && Prim->WasRecentlyRendered(ToleranceSeconds))
		{
			return true;
		}
	}

	return false;
}
