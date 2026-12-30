// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "AbilitySystem/DataAsset/YCNCharacterClassInfoDataAsset.h"
#include "YCNAbilitySystemLibrary.generated.h"

class UAbilitySystemComponent;
class UYCNCharacterClassInfoDataAsset;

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
	static void GiveStartupAbilities(const UObject* WorldContextObject, UAbilitySystemComponent* InASC, ECharacterClass InCharacterClass);

	//获取角色职业信息数据资产
	UFUNCTION(BlueprintCallable, Category = "YCN Ability System Library")
	static UYCNCharacterClassInfoDataAsset* GetCharacterClassInfoData(const UObject* WorldContextObject);

	//是否被阻挡了
	UFUNCTION(BlueprintPure, Category = "YCN Ability System Library")
	static bool IsBlockedHit(const FGameplayEffectContextHandle& InEffectContextHandle);

	//是否暴击了
	UFUNCTION(BlueprintPure, Category = "YCN Ability System Library")
	static bool IsCriticalHit(const FGameplayEffectContextHandle& InEffectContextHandle);

	//设置是否被阻挡
	UFUNCTION(BlueprintCallable, Category = "YCN Ability System Library")
	static void SetIsBlockedHit(UPARAM(ref) FGameplayEffectContextHandle& InEffectContextHandle, bool bInIsBlockedHit);

	//设置是否暴击
	UFUNCTION(BlueprintCallable, Category = "YCN Ability System Library")
	static void SetIsCriticalHit(UPARAM(ref) FGameplayEffectContextHandle& InEffectContextHandle, bool bInIsCriticalHit);

	//获取半径内存活玩家
	UFUNCTION(BlueprintCallable, Category = "YCN Ability System Library", meta = (WorldContext = "WorldContextObject"))
	static void GetLivePlayerWithinRadius(const UObject* WorldContextObject, TArray<AActor*>& OutOverlappingActors, 
		UPARAM(ref) TArray<AActor*>& ActorToIgnore, float Radius, const FVector& SphereOrigin);

	//检查是否为敌人
	UFUNCTION(BlueprintPure, Category = "YCN Ability System Library")
	static bool IsNoFriend(AActor* FirstActor, AActor* SecondActor);
};
