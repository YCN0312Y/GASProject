// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "YCNAttributeInfoDataAsset.generated.h"

//属性信息
USTRUCT(BlueprintType)
struct FYCNAttributeInfoEntry
{
	GENERATED_BODY()

	//属性标签
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "YCN.Attributes"))
	FGameplayTag AttributeTag = FGameplayTag();

	//属性名称
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FText AttributeName = FText();

	//属性描述
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FText AttributeDesription = FText();

	//属性值
	UPROPERTY(BlueprintReadOnly)
	float AttributeValue = 0.f;
};

UCLASS()
class GASPROJECT_API UYCNAttributeInfoDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	//属性信息
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<FYCNAttributeInfoEntry>AttributeInfo;

	//根据标签查找属性信息
	FYCNAttributeInfoEntry FindAttributeInfoForTag(const FGameplayTag& InAttributeTag, bool bLogNotFound = false);
};
