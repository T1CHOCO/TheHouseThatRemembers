#include "InteractableComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "THRRGameInstance.h"

UInteractableComponent::UInteractableComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

FText UInteractableComponent::GetInteractionPrompt_Implementation() const
{
	if (const UWorld* World = GetWorld())
	{
		const UTHRRGameInstance* GI = World->GetGameInstance<UTHRRGameInstance>();
		if (!RequiredKeyId.IsNone() && (!GI || !GI->HasKey(RequiredKeyId)))
		{
			return LockedText;
		}
		if (!RequiredTapeId.IsNone() && (!GI || !GI->HasTape(RequiredTapeId)))
		{
			return MissingTapeText;
		}
	}

	return PromptText;
}

bool UInteractableComponent::CanInteract_Implementation(AActor* Interactor) const
{
	if (bSingleUse && bConsumed)
	{
		return false;
	}

	return true;
}

void UInteractableComponent::Interact_Implementation(AActor* Interactor)
{
	if (bSingleUse && bConsumed)
	{
		return;
	}

	UWorld* World = GetWorld();
	UTHRRGameInstance* GI = World ? World->GetGameInstance<UTHRRGameInstance>() : nullptr;

	if (!RequiredKeyId.IsNone() && (!GI || !GI->HasKey(RequiredKeyId)))
	{
		OnInteractionDenied.Broadcast(LockedText);
		return;
	}

	if (!RequiredTapeId.IsNone() && (!GI || !GI->HasTape(RequiredTapeId)))
	{
		OnInteractionDenied.Broadcast(MissingTapeText);
		return;
	}

	if (GI)
	{
		if (!GrantKeyId.IsNone())
		{
			GI->CollectKey(GrantKeyId);
		}
		if (!GrantFuseId.IsNone())
		{
			GI->CollectFuse(GrantFuseId);
		}
		if (!GrantTapeId.IsNone())
		{
			GI->CollectTape(GrantTapeId);
		}
		if (!OptionalClue.ClueId.IsNone())
		{
			GI->RegisterClue(OptionalClue);
		}
	}

	bConsumed = true;
	OnInteracted.Broadcast(Interactor);

	if (bDestroyOwnerAfterUse && GetOwner())
	{
		GetOwner()->Destroy();
	}
}
