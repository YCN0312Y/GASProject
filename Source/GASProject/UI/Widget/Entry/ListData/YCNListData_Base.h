// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "YCNListData_Base.generated.h"

#define MAKE_SET_GET(Type, Value)\
void Set##Value(const Type& In##Value) { Value = In##Value; }\
Type Get##Value()const { return Value; }

UCLASS(Abstract)
class GASPROJECT_API UYCNListData_Base : public UObject
{
	GENERATED_BODY()
	
private:
	//数据ID
	UPROPERTY(Transient)
	FName DataID;
	//数据显示名称
	UPROPERTY(Transient)
	FText DataDisplayText;
	//数据值
	UPROPERTY(Transient)
	int32 DataDefaultValue;
	//数据图标
	UPROPERTY(Transient)
	TSoftObjectPtr<UTexture2D>DataImage;

public:
	MAKE_SET_GET(FName, DataID);
	MAKE_SET_GET(FText, DataDisplayText);
	MAKE_SET_GET(int32, DataDefaultValue);
	MAKE_SET_GET(TSoftObjectPtr<UTexture2D>, DataImage);
};
