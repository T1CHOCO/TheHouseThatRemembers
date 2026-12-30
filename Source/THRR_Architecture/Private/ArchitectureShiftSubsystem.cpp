#include "ArchitectureShiftSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "MemoryStateDataAsset.h"
#include "ModularBay.h"
#include "THRRGameInstance.h"
#include "THRRWorldStateSubsystem.h"
#include "THRR_Core.h"

void UArchitectureShiftSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (PendingSwaps.Num() == 0)
	{
		FlushAccumulator = 0.0f;
		return;
	}

	FlushAccumulator += DeltaTime;
	if (FlushAccumulator >= FlushPollIntervalSeconds)
	{
		FlushAccumulator = 0.0f;
		FlushPendingSwaps();
	}
}

TStatId UArchitectureShiftSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UArchitectureShiftSubsystem, STATGROUP_Tickables);
}

bool UArchitectureShiftSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void UArchitectureShiftSubsystem::RegisterBay(AModularBay* Bay)
{
	if (!Bay)
	{
		return;
	}

	RegisteredBays.AddUnique(Bay);
}

void UArchitectureShiftSubsystem::UnregisterBay(AModularBay* Bay)
{
	RegisteredBays.RemoveAll([Bay](const TWeakObjectPtr<AModularBay>& Entry)
	{
		return !Entry.IsValid() || Entry.Get() == Bay;
	});
}

void UArchitectureShiftSubsystem::RegisterStateDataAsset(UMemoryStateDataAsset* StateAsset)
{
	if (!StateAsset)
	{
		return;
	}

	StateDataMap.Add(StateAsset->State, StateAsset);
}

bool UArchitectureShiftSubsystem::RequestSocketSwap(FName SocketGroupId, EMemoryState TargetState, bool bGuaranteedOccluded)
{
	if (SocketGroupId.IsNone())
	{
		return false;
	}

	if (CanSwapSocketSafely(SocketGroupId, bGuaranteedOccluded))
	{
		// Remove any stale queued swap for the same socket so state doesn't revert later.
		PendingSwaps.RemoveAll([SocketGroupId](const FTHRRPendingBaySwap& Entry)
		{
			return Entry.SocketGroupId == SocketGroupId;
		});
		ExecuteSocketSwap(SocketGroupId, TargetState);
		return true;
	}

	// Deduplicate by socket ID so repeated triggers update rather than stack.
	if (FTHRRPendingBaySwap* Existing = PendingSwaps.FindByPredicate(
		[SocketGroupId](const FTHRRPendingBaySwap& Entry)
		{
			return Entry.SocketGroupId == SocketGroupId;
		}))
	{
		Existing->TargetState = TargetState;
		return false;
	}

	FTHRRPendingBaySwap Pending;
	Pending.SocketGroupId = SocketGroupId;
	Pending.TargetState = TargetState;
	Pending.bGuaranteedOccluded = false;
	PendingSwaps.Add(Pending);

	UE_LOG(LogTHRR, Log, TEXT("Queued swap for socket '%s' until occluded."), *SocketGroupId.ToString());
	return false;
}

void UArchitectureShiftSubsystem::ApplyGlobalMemoryState(EMemoryState NewState, bool bForceImmediate)
{
	if (UWorld* World = GetWorld())
	{
		if (UTHRRGameInstance* GI = World->GetGameInstance<UTHRRGameInstance>())
		{
			GI->SetMemoryState(NewState);
		}
	}

	PushStateDataToEnvironment(NewState);

	TSet<FName> Sockets;
	for (const TWeakObjectPtr<AModularBay>& WeakBay : RegisteredBays)
	{
		if (const AModularBay* Bay = WeakBay.Get())
		{
			if (!Bay->SocketGroupId.IsNone())
			{
				Sockets.Add(Bay->SocketGroupId);
			}
		}
	}

	for (const FName& SocketId : Sockets)
	{
		RequestSocketSwap(SocketId, NewState, bForceImmediate);
	}
}

void UArchitectureShiftSubsystem::FlushPendingSwaps()
{
	for (int32 Index = PendingSwaps.Num() - 1; Index >= 0; --Index)
	{
		const FTHRRPendingBaySwap Swap = PendingSwaps[Index];
		if (CanSwapSocketSafely(Swap.SocketGroupId, Swap.bGuaranteedOccluded))
		{
			ExecuteSocketSwap(Swap.SocketGroupId, Swap.TargetState);
			PendingSwaps.RemoveAt(Index);
		}
	}
}

bool UArchitectureShiftSubsystem::CanSwapSocketSafely(FName SocketGroupId, bool bGuaranteedOccluded) const
{
	if (bGuaranteedOccluded)
	{
		return true;
	}

	for (const TWeakObjectPtr<AModularBay>& WeakBay : RegisteredBays)
	{
		const AModularBay* Bay = WeakBay.Get();
		if (Bay && Bay->SocketGroupId == SocketGroupId && Bay->IsBayActive())
		{
			if (Bay->IsAnyAttachedMeshRecentlyRendered(0.2f))
			{
				return false;
			}
		}
	}

	return true;
}

void UArchitectureShiftSubsystem::ExecuteSocketSwap(FName SocketGroupId, EMemoryState TargetState)
{
	for (const TWeakObjectPtr<AModularBay>& WeakBay : RegisteredBays)
	{
		AModularBay* Bay = WeakBay.Get();
		if (!Bay || Bay->SocketGroupId != SocketGroupId)
		{
			continue;
		}

		const bool bShouldActivate = Bay->IsValidForState(TargetState);
		Bay->SetBayActive(bShouldActivate);
	}

	UE_LOG(LogTHRR, Log, TEXT("Swapped socket '%s' to state %d."), *SocketGroupId.ToString(), static_cast<int32>(TargetState));
	OnBaySocketSwapped.Broadcast(SocketGroupId, TargetState);
}

void UArchitectureShiftSubsystem::PushStateDataToEnvironment(EMemoryState State)
{
	const TObjectPtr<UMemoryStateDataAsset>* Found = StateDataMap.Find(State);
	if (!Found || !(*Found))
	{
		return;
	}

	const UMemoryStateDataAsset* Asset = Found->Get();
	if (UWorld* World = GetWorld())
	{
		if (UTHRRWorldStateSubsystem* EnvSub = World->GetSubsystem<UTHRRWorldStateSubsystem>())
		{
			EnvSub->SetTargetWeather(Asset->WindIntensity, Asset->RainIntensity, Asset->SurfaceWetness);
			EnvSub->SetTargetMemoryCorruption(Asset->MemoryCorruption);
		}
	}
}
