// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "YCNCharacterBase.generated.h"

class USkeletalMeshComponent;
class UAbilitySystemComponent;
class UAttributeSet;
class UGameplayEffect;

UCLASS(Abstract)
class GASPROJECT_API AYCNCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AYCNCharacterBase();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

protected:
	virtual void BeginPlay() override;

protected:
	//武器
	UPROPERTY(VisibleAnywhere, Category = "YCN|Weapon")
	TObjectPtr<USkeletalMeshComponent>Weapon;

	//能力系统组件
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent>AbilitySystemComponent;

	//属性集
	UPROPERTY()
	TObjectPtr<UAttributeSet>AttributeSet;

	//默认主属性集
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|AttributeSet")
	TSubclassOf<UGameplayEffect>DefaultPrimaryAttributes;
protected:
	//初始化角色能力信息
	virtual void InitAbilityActorInfo() {};

	void InitPrimaryAttributes() const;

public:
	UAttributeSet* GetAttributeSet() const { return AttributeSet; }
};
