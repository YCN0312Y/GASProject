// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GameplayTagContainer.h"
#include "YCNCombatInterface.generated.h"

class UAnimMontage;
class UNiagaraSystem;
class USoundBase;

USTRUCT(BlueprintType)
struct FTaggedMontage
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UAnimMontage>Montage = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "YCN.Montage.Attack"))
	FGameplayTag MontageTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "YCN.CombatSocket"))
	FGameplayTag SocketTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<USoundBase>ImpactSound = nullptr;
};

UINTERFACE(MinimalAPI, BlueprintType)
class UYCNCombatInterface : public UInterface
{
	GENERATED_BODY()
};

class GASPROJECT_API IYCNCombatInterface
{
	GENERATED_BODY()

public:
	virtual int32 GetActorLevel() { return 0; }

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "YCNC|CombatInterface")
	FVector GetCombatSocketLocation(const FGameplayTag& MontageTag);

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent, Category = "YCNC|CombatInterface")
	void UpdateFacingTarget(const FVector& Target);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "YCNC|CombatInterface")
	UAnimMontage* GetHitReactAnimMontage();

	virtual void Death() = 0;

	//是否已死亡
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "YCNC|CombatInterface")
	bool IsDeath()const;
	//获取实体
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "YCNC|CombatInterface")
	AActor* GetAvatar();

	//获取攻击蒙太奇列表
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "YCNC|CombatInterface")
	TArray<FTaggedMontage>GetAttackMontages();

	//获取击中特效
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "YCNC|CombatInterface")
	UNiagaraSystem* GetImpactEffect()const;

	//根据标签获取蒙太奇结构体
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "YCNC|CombatInterface")
	FTaggedMontage GetTaggedMontageByTag(const FGameplayTag& MontageTag);
};
