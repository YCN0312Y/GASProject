// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/YCNGameplayAbility.h"
#include "YCNGA_ProjectileSpell.generated.h"

class AYCNProjectileBase;
class UGameplayEffect;

UCLASS()
class GASPROJECT_API UYCNGA_ProjectileSpell : public UYCNGameplayAbility
{
	GENERATED_BODY()

protected:
	//激活能力
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)override;
	
protected:
	//投射物类
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN")
	TSubclassOf<AYCNProjectileBase>ProjectileClass;

	//伤害效果类
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN")
	TSubclassOf<UGameplayEffect>DamageEffectClass;
protected:
	UFUNCTION(BlueprintCallable, Category = "YCN")
	void SpawnProjectile(const FVector& ProjectileTargetLocation);
};
