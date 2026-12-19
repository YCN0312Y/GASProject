// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "YCNInputConfigDataAsset.generated.h"

class UInputAction;

USTRUCT(BlueprintType)
struct FYCNInputAction
{
	GENERATED_BODY()

	//输入标签
	UPROPERTY(EditDefaultsOnly)
	FGameplayTag InputTag = FGameplayTag();

	//输入动作
	UPROPERTY(EditDefaultsOnly)
	const UInputAction* InputAction = nullptr;
};

UCLASS()
class GASPROJECT_API UYCNInputConfigDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	//技能输入动作集合
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|InpuConfigtDataAsset", meta = (Categories = "YCN.Input"))
	TArray<FYCNInputAction>AbilityInputActions;

	//根据标签查询技能输入动作
	const UInputAction* FindAbilityInputActionForTag(UPARAM(meta = (Categories = "YCN.Input")) const FGameplayTag& InInputTag)const;
};
