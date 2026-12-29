// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/YCNGameplayAbility.h"
#include "YCNGA_Damage.generated.h"

/**
 * 
 */
UCLASS()
class GASPROJECT_API UYCNGA_Damage : public UYCNGameplayAbility
{
	GENERATED_BODY()
	
protected:
	//伤害效果类
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN")
	TSubclassOf<UGameplayEffect>DamageEffectClass;
	//伤害类型
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|GameplayAbility")
	TMap<FGameplayTag, FScalableFloat>DamageTypes;

public:
	//施加伤害
	UFUNCTION(BlueprintCallable, Category = "YCN | Damage Ability")
	void CauseDamage(AActor* TargetActor);
};
