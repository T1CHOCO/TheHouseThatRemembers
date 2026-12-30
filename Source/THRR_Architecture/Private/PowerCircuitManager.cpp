#include "PowerCircuitManager.h"
#include "Components/LightComponent.h"
#include "Engine/World.h"
#include "THRRGameInstance.h"
#include "THRR_Core.h"
#include "TimerManager.h"

APowerCircuitManager::APowerCircuitManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void APowerCircuitManager::BeginPlay()
{
	Super::BeginPlay();

	for (AActor* RedActor : EmergencyRedLightActors)
	{
		SetActorLightsVisible(RedActor, true);
	}

	for (AActor* BankActor : FluorescentBankActors)
	{
		SetActorLightsVisible(BankActor, false);
	}
}

void APowerCircuitManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(BankStartupTimer);
	}

	Super::EndPlay(EndPlayReason);
}

bool APowerCircuitManager::TryInsertFuse()
{
	if (bPowerRestored || InstalledFuses >= RequiredFuseCount)
	{
		return false;
	}

	if (UWorld* World = GetWorld())
	{
		if (const UTHRRGameInstance* GI = World->GetGameInstance<UTHRRGameInstance>())
		{
			if (GI->GetCollectedFuseCount() <= InstalledFuses)
			{
				return false;
			}
		}
	}

	++InstalledFuses;
	UE_LOG(LogTHRR, Log, TEXT("Breaker bay fuse installed (%d / %d)"), InstalledFuses, RequiredFuseCount);
	return true;
}

bool APowerCircuitManager::TryRestorePower()
{
	if (bPowerRestored || InstalledFuses < RequiredFuseCount)
	{
		return false;
	}

	bPowerRestored = true;
	NextBankIndex = 0;

	if (UWorld* World = GetWorld())
	{
		if (UTHRRGameInstance* GI = World->GetGameInstance<UTHRRGameInstance>())
		{
			GI->SetFacilityPowerRestored(true);
		}

		if (FluorescentBankActors.Num() == 0)
		{
			for (AActor* RedActor : EmergencyRedLightActors)
			{
				SetActorLightsVisible(RedActor, false);
			}
			OnPowerSequenceComplete.Broadcast();
			return true;
		}

		World->GetTimerManager().SetTimer(
			BankStartupTimer,
			this,
			&APowerCircuitManager::StepRestoreNextBank,
			FMath::Max(0.1f, BankStartupIntervalSeconds),
			true,
			0.05f);
	}

	return true;
}

void APowerCircuitManager::StepRestoreNextBank()
{
	if (FluorescentBankActors.IsValidIndex(NextBankIndex))
	{
		SetActorLightsVisible(FluorescentBankActors[NextBankIndex], true);
		OnLightBankRestored.Broadcast(NextBankIndex);
		++NextBankIndex;
		return;
	}

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(BankStartupTimer);
	}

	for (AActor* RedActor : EmergencyRedLightActors)
	{
		SetActorLightsVisible(RedActor, false);
	}

	OnPowerSequenceComplete.Broadcast();
}

void APowerCircuitManager::SetActorLightsVisible(AActor* TargetActor, bool bVisible) const
{
	if (!TargetActor)
	{
		return;
	}

	TInlineComponentArray<ULightComponent*> Lights;
	TargetActor->GetComponents(Lights);
	for (ULightComponent* Light : Lights)
	{
		Light->SetVisibility(bVisible);
	}
}
