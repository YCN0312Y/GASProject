// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"
#include "YCNPlayerState.generated.h"

class UAbilitySystemComponent;
class UAttributeSet;

UCLASS()
class GASPROJECT_API AYCNPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:
	AYCNPlayerState();

public:
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

protected:
	//能力系统组件
	UPROPERTY(VisibleAnywhere, Category = "YCN|GAS")
	TObjectPtr<UAbilitySystemComponent>AbilitySystemComponent;

	//属性集
	UPROPERTY()
	TObjectPtr<UAttributeSet>AttributeSet;

public:
	UAttributeSet* GetAttributeSet()const { return AttributeSet; }
};
