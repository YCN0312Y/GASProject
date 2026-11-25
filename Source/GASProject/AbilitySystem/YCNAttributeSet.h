// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "YCNAttributeSet.generated.h"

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
	UPROPERTY()
	TObjectPtr<ACharacter>SourceCharacter = nullptr;

	//目标
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent>TargetASC = nullptr;
	UPROPERTY()
	TObjectPtr<AActor>TargetAvatarActor = nullptr;
	UPROPERTY()
	TObjectPtr<AController>TargetController = nullptr;
	UPROPERTY()
	TObjectPtr<ACharacter>TargetCharacter = nullptr;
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
	//生命值
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, Category = "YCN|AttributeSet")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, Health);
	//最大生命值
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth, Category = "YCN|AttributeSet")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, MaxHealth);
	//魔法值
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Mana, Category = "YCN|AttributeSet")
	FGameplayAttributeData Mana;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, Mana);
	//最大魔法值
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxMana, Category = "YCN|AttributeSet")
	FGameplayAttributeData MaxMana;
	ATTRIBUTE_ACCESSORS(UYCNAttributeSet, MaxMana);

	FEffectProperties EffectProperties;
private:
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldHealth);

	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldHealth);

	UFUNCTION()
	void OnRep_Mana(const FGameplayAttributeData& OldHealth);

	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldHealth);

	//设置效果属性
	void SetEffectProperties(const FGameplayEffectModCallbackData& InData, FEffectProperties& InProps)const;
};
