// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "AbilitySystem/YCNAbilitySystemGlobals.h"
#include "YCNStructType.h"

FGameplayEffectContext* UYCNAbilitySystemGlobals::AllocGameplayEffectContext() const
{
	return new FYCNGameplayEffectContext();
}
