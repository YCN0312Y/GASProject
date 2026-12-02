// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Components/YCNAbilitySystemComponent.h"

void UYCNAbilitySystemComponent::EffectApplied(UAbilitySystemComponent* InASC, const FGameplayEffectSpec& InEffectSpec, FActiveGameplayEffectHandle InEffectHandle)
{
	FGameplayTagContainer TagContainer;
	InEffectSpec.GetAllAssetTags(TagContainer);

	OnEffectAssetTags.Broadcast(TagContainer);
}

void UYCNAbilitySystemComponent::AbilityActorInfoSet()
{
	//任何GameplayEffect效果施加到当前 UYCNAbilitySystemComponent 身上就调用
	OnGameplayEffectAppliedDelegateToSelf.AddUObject(this, &UYCNAbilitySystemComponent::EffectApplied);
}
