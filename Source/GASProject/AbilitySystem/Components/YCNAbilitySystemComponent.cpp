// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/AbilitySystem/Components/YCNAbilitySystemComponent.h"
#include "GASProject/AbilitySystem/Abilities/YCNGameplayAbility.h"

void UYCNAbilitySystemComponent::AbilityActorInfoSet()
{
	//任何GameplayEffect效果施加到当前 UYCNAbilitySystemComponent 身上就调用
	OnGameplayEffectAppliedDelegateToSelf.AddUObject(this, &UYCNAbilitySystemComponent::Client_EffectApplied);
}

void UYCNAbilitySystemComponent::AddCharacterAbilities(const TArray<TSubclassOf<UGameplayAbility>>& InStartupAbilities)
{
	for (const TSubclassOf<UGameplayAbility>& AbilityClass : InStartupAbilities)
	{
		FGameplayAbilitySpec AbilitySpec(AbilityClass, 1);
		if (const UYCNGameplayAbility* YCNGA = Cast<UYCNGameplayAbility>(AbilitySpec.Ability))
		{
			if (YCNGA->StartInputTag.IsValid())
			{
				AbilitySpec.DynamicAbilityTags.AddTag(YCNGA->StartInputTag);
			}
		}
		GiveAbility(AbilitySpec);
	}
}

void UYCNAbilitySystemComponent::AbilityInputTagHeld(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid())return;

	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InInputTag))
		{
			AbilitySpecInputPressed(AbilitySpec);
			if (!AbilitySpec.IsActive())
			{
				TryActivateAbility(AbilitySpec.Handle);
			}
		}
	}
}

void UYCNAbilitySystemComponent::AbilityInputTagReleased(const FGameplayTag& InInputTag)
{
	if (!InInputTag.IsValid())return;

	for (FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		if (AbilitySpec.DynamicAbilityTags.HasTagExact(InInputTag))
		{
			AbilitySpecInputReleased(AbilitySpec);
		}
	}
}

void UYCNAbilitySystemComponent::Client_EffectApplied_Implementation(UAbilitySystemComponent* InASC, const FGameplayEffectSpec& InEffectSpec, FActiveGameplayEffectHandle InEffectHandle)
{
	FGameplayTagContainer TagContainer;
	InEffectSpec.GetAllAssetTags(TagContainer);

	OnEffectAssetTags.Broadcast(TagContainer);
}
