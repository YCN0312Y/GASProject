// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayTagContainer.h"
#include "YCNGameplayAbility.generated.h"

UCLASS()
class GASPROJECT_API UYCNGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	//开始输入标签
	UPROPERTY(EditDefaultsOnly, Category = "YCN|GameplayAbility", meta = (Categories = "YCN"))
	FGameplayTag StartInputTag;
	//伤害
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|GameplayAbility")
	FScalableFloat Damage;
};
