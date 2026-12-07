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

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
protected:
	//能力系统组件
	UPROPERTY(VisibleAnywhere, Category = "YCN|GAS")
	TObjectPtr<UAbilitySystemComponent>AbilitySystemComponent;

	//属性集
	UPROPERTY()
	TObjectPtr<UAttributeSet>AttributeSet;

private:
	//等级
	UPROPERTY(VisibleAnywhere, ReplicatedUsing = OnRep_Level, Category = "YCN|Player")
	int32 Level = 1;

private:
	UFUNCTION()
	void OnRep_Level(int32 OldLevel);

public:
	UAttributeSet* GetAttributeSet()const { return AttributeSet; }
	FORCEINLINE int32 GetPlayerLevel()const { return Level; }
};
