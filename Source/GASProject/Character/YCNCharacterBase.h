// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "YCNCharacterBase.generated.h"

class USkeletalMeshComponent;
class UAbilitySystemComponent;
class UAttributeSet;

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
	UPROPERTY(EditDefaultsOnly, Category = "YCN|Weapon")
	TObjectPtr<USkeletalMeshComponent>Weapon;

	//能力系统组件
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent>AbilitySystemComponent;

	//属性集
	UPROPERTY()
	TObjectPtr<UAttributeSet>AttributeSet;

protected:
	//初始化角色能力信息
	virtual void InitAbilityActorInfo() {};

public:
	UAttributeSet* GetAttributeSet()const { return AttributeSet; }
};
