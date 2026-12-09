// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "GameplayTagContainer.h"
#include "YCNListData_Base.generated.h"

#define MAKE_SET_GET(Type, Value)\
void Set##Value(const Type& In##Value) { Value = In##Value; }\
Type Get##Value()const { return Value; }

struct FYCNAttributeInfoEntry;

UCLASS(Abstract)
class GASPROJECT_API UYCNListData_Base : public UObject
{
	GENERATED_BODY()

public:
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnListDataUpdated, UYCNListData_Base*);
	FOnListDataUpdated OnListDataUpdated;
	
private:
	//数据ID
	UPROPERTY(Transient)
	FName DataID;

	//数据标签
	UPROPERTY(Transient)
	FGameplayTag DataTag;

	//数据显示名称
	UPROPERTY(Transient)
	FText DataDisplayText;

	//属性描述
	UPROPERTY(Transient)
	FText DataDescription;

	//数据值
	UPROPERTY(Transient)
	float DataValue = 0.f;

	//数据图标
	UPROPERTY(Transient)
	TSoftObjectPtr<UTexture2D> DataImage;
public:
	MAKE_SET_GET(FName, DataID);
	MAKE_SET_GET(FGameplayTag, DataTag);
	MAKE_SET_GET(FText, DataDisplayText);
	MAKE_SET_GET(FText, DataDescription);
	MAKE_SET_GET(float, DataValue);
	MAKE_SET_GET(TSoftObjectPtr<UTexture2D>, DataImage);

	//更新属性信息
	void UpdateFromAttributeInfo(const FYCNAttributeInfoEntry& InInfo);
};
