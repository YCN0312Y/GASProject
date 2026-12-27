// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "YCNAttributeSet.generated.h"

class ACharacter;

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

USTRUCT()
struct FEffectProperties
{
	GENERATED_BODY()

	FEffectProperties(){}

	//效果上下文句柄
	FGameplayEffectContextHandle EffectContextHandle;

	//源
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent>SourceASC = nullptr;
	UPROPERTY()
	TObjectPtr<AActor>SourceAvatarActor = nullptr;
	UPROPERTY()
	TObjectPtr<AController>SourceController = nullptr;

	ACharacter* GetSourceCharacter()const
	{
		return Cast<ACharacter>(SourceAvatarActor);
	}

	//目标
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent>TargetASC = nullptr;
	UPROPERTY()
	TObjectPtr<AActor>TargetAvatarActor = nullptr;
	UPROPERTY()
	TObjectPtr<AController>TargetController = nullptr;

	ACharacter* GetTargetCharacter()const
	{
		return Cast<ACharacter>(TargetAvatarActor);
	}
};

UCLASS()
class GASPROJECT_API UYCNAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
public:
	UYCNAttributeSet();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	//属性变更前更改
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)override;

	//属性变更后更改
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)override;
public:
	/* 主要属性 */
	//力量
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Strength, Category = "YCN|Primary Attributes")
	FGameplayAttributeData Strength;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, Strength);
	//智力
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Intelligence, Category = "YCN|Primary Attributes")
	FGameplayAttributeData Intelligence;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, Intelligence);
	//韧性
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Resilience, Category = "YCN|Primary Attributes")
	FGameplayAttributeData Resilience;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, Resilience);
	//活力
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Vigor, Category = "YCN|Primary Attributes")
	FGameplayAttributeData Vigor;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, Vigor);

	/* 次要属性 */
	//防御力
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Armor, Category = "YCN|Secondary Attributes")
	FGameplayAttributeData Armor;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, Armor);
	//物理穿透
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_ArmorPenetration, Category = "YCN|Secondary Attributes")
	FGameplayAttributeData ArmorPenetration;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, ArmorPenetration);
	//格挡率
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_BlockChance, Category = "YCN|Secondary Attributes")
	FGameplayAttributeData BlockChance;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, BlockChance);
	//暴击率
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CriticalHitChance, Category = "YCN|Secondary Attributes")
	FGameplayAttributeData CriticalHitChance;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, CriticalHitChance);
	//暴击伤害
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CriticalHitDamage, Category = "YCN|Secondary Attributes")
	FGameplayAttributeData CriticalHitDamage;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, CriticalHitDamage);
	//暴击抗性
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_CriticalHitResistance, Category = "YCN|Secondary Attributes")
	FGameplayAttributeData CriticalHitResistance;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, CriticalHitResistance);
	//生命回复
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_HealthRegeneration, Category = "YCN|Secondary Attributes")
	FGameplayAttributeData HealthRegeneration;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, HealthRegeneration);
	//法力回复
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_ManaRegeneration, Category = "YCN|Secondary Attributes")
	FGameplayAttributeData ManaRegeneration;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, ManaRegeneration);
	//最大生命值
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth, Category = "YCN|Secondary Attributes")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, MaxHealth);
	//最大魔法值
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxMana, Category = "YCN|Secondary Attributes")
	FGameplayAttributeData MaxMana;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, MaxMana);

	/* 抗性属性 */
	//火焰抗性
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_FireResistance, Category = "YCN|Resistance Attributes")
	FGameplayAttributeData FireResistance;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, FireResistance);
	//雷电抗性
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_LightningResistance, Category = "YCN|Secondary Attributes")
	FGameplayAttributeData LightningResistance;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, LightningResistance);
	//法术抗性
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_SpellResistance, Category = "YCN|Secondary Attributes")
	FGameplayAttributeData SpellResistance;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, SpellResistance);
	//物理抗性
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_PhysicalResistance, Category = "YCN|Secondary Attributes")
	FGameplayAttributeData PhysicalResistance;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, PhysicalResistance);

	/* 核心属性 */
	//生命值
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, Category = "YCN|Core Attributes")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, Health);
	//魔法值
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Mana, Category = "YCN|Core Attributes")
	FGameplayAttributeData Mana;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, Mana);

	/* 元属性 */
	//损伤
	UPROPERTY(BlueprintReadOnly, Category = "Meta Attributes")
	FGameplayAttributeData IncomingDamage;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, IncomingDamage);

	//效果属性
	FEffectProperties EffectProperties;

	TMap<FGameplayTag, FGameplayAttribute>TagsToAttributes;
private:
	/* 主要属性 */
	//力量
	UFUNCTION()
	void OnRep_Strength(const FGameplayAttributeData& OldValue);
	//智力
	UFUNCTION()
	void OnRep_Intelligence(const FGameplayAttributeData& OldValue);
	//韧性
	UFUNCTION()
	void OnRep_Resilience(const FGameplayAttributeData& OldValue);
	//活力
	UFUNCTION()
	void OnRep_Vigor(const FGameplayAttributeData& OldValue);

	/* 次要属性 */
	//防御力
	UFUNCTION()
	void OnRep_Armor(const FGameplayAttributeData& OldValue);
	//物理穿透
	UFUNCTION()
	void OnRep_ArmorPenetration(const FGameplayAttributeData& OldValue);
	//格挡率
	UFUNCTION()
	void OnRep_BlockChance(const FGameplayAttributeData& OldValue);
	//暴击率
	UFUNCTION()
	void OnRep_CriticalHitChance(const FGameplayAttributeData& OldValue);
	//暴击伤害
	UFUNCTION()
	void OnRep_CriticalHitDamage(const FGameplayAttributeData& OldValue);
	//暴击抗性
	UFUNCTION()
	void OnRep_CriticalHitResistance(const FGameplayAttributeData& OldValue);
	//生命回复
	UFUNCTION()
	void OnRep_HealthRegeneration(const FGameplayAttributeData& OldValue);
	//法力回复
	UFUNCTION()
	void OnRep_ManaRegeneration(const FGameplayAttributeData& OldValue);
	//最大生命值
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);
	//最大法力值
	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldValue);

	/* 抗性属性 */
	//火焰抗性
	UFUNCTION()
	void OnRep_FireResistance(const FGameplayAttributeData& OldValue);
	//雷电抗性
	UFUNCTION()
	void OnRep_LightningResistance(const FGameplayAttributeData& OldValue);
	//法术抗性
	UFUNCTION()
	void OnRep_SpellResistance(const FGameplayAttributeData& OldValue);
	//物理抗性
	UFUNCTION()
	void OnRep_PhysicalResistance(const FGameplayAttributeData& OldValue);

	/* 核心属性 */
	//生命值
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldValue);
	//魔法值
	UFUNCTION()
	void OnRep_Mana(const FGameplayAttributeData& OldValue);

	//设置源和目标的效果属性
	void SetEffectProperties(const FGameplayEffectModCallbackData& Data, FEffectProperties& InProps)const;

	//显示浮动文本
	void ShowFloatingText(const FEffectProperties& InProps, float InDamageValue, bool bBlockedHit, bool bCriticalHit)const;
};
