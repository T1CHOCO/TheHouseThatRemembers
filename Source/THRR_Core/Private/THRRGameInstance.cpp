#include "THRRGameInstance.h"
#include "THRR_Core.h"

void UTHRRGameInstance::SetMemoryState(EMemoryState NewState)
{
	if (CurrentMemoryState == NewState)
	{
		return;
	}

	CurrentMemoryState = NewState;
	UE_LOG(LogTHRR, Log, TEXT("Memory state transitioned to %d"), static_cast<int32>(NewState));
	OnMemoryStateChanged.Broadcast(CurrentMemoryState);
}

void UTHRRGameInstance::SetCurrentZone(ETHRRZoneId NewZone)
{
	if (CurrentZone == NewZone)
	{
		return;
	}

	CurrentZone = NewZone;
	UE_LOG(LogTHRR, Log, TEXT("Player zone changed to %d"), static_cast<int32>(NewZone));
	OnZoneChanged.Broadcast(CurrentZone);
}

void UTHRRGameInstance::CollectKey(FName KeyId)
{
	if (KeyId.IsNone() || CollectedKeys.Contains(KeyId))
	{
		return;
	}

	CollectedKeys.Add(KeyId);
	UE_LOG(LogTHRR, Log, TEXT("Collected key: %s"), *KeyId.ToString());
	OnKeyCollected.Broadcast(KeyId);
}

bool UTHRRGameInstance::HasKey(FName KeyId) const
{
	return !KeyId.IsNone() && CollectedKeys.Contains(KeyId);
}

void UTHRRGameInstance::CollectFuse(FName FuseId)
{
	if (FuseId.IsNone() || CollectedFuses.Contains(FuseId))
	{
		return;
	}

	CollectedFuses.Add(FuseId);
	UE_LOG(LogTHRR, Log, TEXT("Collected fuse: %s (Total: %d)"), *FuseId.ToString(), CollectedFuses.Num());
}

bool UTHRRGameInstance::HasFuse(FName FuseId) const
{
	return !FuseId.IsNone() && CollectedFuses.Contains(FuseId);
}

void UTHRRGameInstance::CollectTape(FName TapeId)
{
	if (TapeId.IsNone() || CollectedTapes.Contains(TapeId))
	{
		return;
	}

	CollectedTapes.Add(TapeId);
	UE_LOG(LogTHRR, Log, TEXT("Collected tape: %s"), *TapeId.ToString());
	OnTapeCollected.Broadcast(TapeId);
}

bool UTHRRGameInstance::HasTape(FName TapeId) const
{
	return !TapeId.IsNone() && CollectedTapes.Contains(TapeId);
}

void UTHRRGameInstance::RegisterClue(const FTHRRClueRecord& Clue)
{
	if (Clue.ClueId.IsNone())
	{
		return;
	}

	DiscoveredClues.Add(Clue.ClueId, Clue);
	UE_LOG(LogTHRR, Log, TEXT("Registered clue: %s"), *Clue.ClueId.ToString());
}

bool UTHRRGameInstance::HasClue(FName ClueId) const
{
	return !ClueId.IsNone() && DiscoveredClues.Contains(ClueId);
}

void UTHRRGameInstance::SetFacilityPowerRestored(bool bRestored)
{
	if (bFacilityPowerRestored == bRestored)
	{
		return;
	}

	bFacilityPowerRestored = bRestored;
	UE_LOG(LogTHRR, Log, TEXT("Facility power restored: %s"), bRestored ? TEXT("TRUE") : TEXT("FALSE"));
	OnFacilityPowerChanged.Broadcast(bFacilityPowerRestored);
}
