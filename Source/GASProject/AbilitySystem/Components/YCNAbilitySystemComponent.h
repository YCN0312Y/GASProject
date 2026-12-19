// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GameplayTagContainer.h"
#include "YCNAbilitySystemComponent.generated.h"

UCLASS()
class GASPROJECT_API UYCNAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
	
public:
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnEffectAssetTags, const FGameplayTagContainer&);
	FOnEffectAssetTags OnEffectAssetTags;

public:
	//添加效果的绑定回调
	void AbilityActorInfoSet();
	//添加角色技能
	void AddCharacterAbilities(const TArray<TSubclassOf<UGameplayAbility>>& InStartupAbilities);

	void AbilityInputTagHeld(const FGameplayTag& InInputTag);
	void AbilityInputTagReleased(const FGameplayTag& InInputTag);

protected:
	//效果应用
	UFUNCTION(Client, Reliable)
	void Client_EffectApplied(UAbilitySystemComponent* InASC, const FGameplayEffectSpec& InEffectSpec, FActiveGameplayEffectHandle InEffectHandle);

};
