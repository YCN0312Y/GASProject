// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "AbilitySystem/DataAsset/YCNCharacterClassInfoDataAsset.h"
#include "YCNAbilitySystemLibrary.generated.h"

class UAbilitySystemComponent;

UCLASS()
class GASPROJECT_API UYCNAbilitySystemLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
private:
	static void ApplyGESpecToSelf(TSubclassOf<UGameplayEffect>InGE, float Level, UAbilitySystemComponent* InASC);

public:
	//初始化敌人默认属性
	UFUNCTION(BlueprintCallable, Category = "YCN Ability System Library")
	static void InitDefaultAttributes(const UObject* WorldContextObject, UAbilitySystemComponent* InASC, ECharacterClass InCharacterClass, float Level);

	//游戏给对应Actor的ASC的能力列表添加能力
	UFUNCTION(BlueprintCallable, Category = "YCN Ability System Library")
	static void GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* InASC);
};
