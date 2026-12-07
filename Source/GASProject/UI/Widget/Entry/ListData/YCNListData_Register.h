// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "YCNListData_Register.generated.h"

class UYCNListData_Base;
class UYCNListData_Text;
class UYCNListData_Value;
class UYCNListData_ModValue;

UCLASS()
class GASPROJECT_API UYCNListData_Register : public UObject
{
	GENERATED_BODY()
	
private:
	//注册的数据列表
	UPROPERTY(Transient)
	TArray<UYCNListData_Base*>RegisterDataList;
public:
	//初始化注册数据
	void InitRegisterData();

	//获取注册的数据列表
	const TArray<UYCNListData_Base*>& GetRegisterDataList()const { return RegisterDataList; }
private:
	//初始化属性列表
	void InitAttributesList();

	//创建文本数据
	void CreateTextData(UYCNListData_Text* InData, const FName& InDataID, const FText& InDisplayText);

	//创建值数据
	void CreateValueData(UYCNListData_Value* InData, const FName& InDataID, const FText& InDisplayText,
		int32 InDataDefaultValue);

	//创建修改值数据
	void CreateModValueData(UYCNListData_ModValue* InData, const FName& InDataID, const FText& InDisplayText,
		int32 InDataDefaultValue);
};
