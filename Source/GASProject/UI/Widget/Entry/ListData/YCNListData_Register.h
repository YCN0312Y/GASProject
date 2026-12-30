// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "GameplayTagContainer.h"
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

	//标签映射数据表
	UPROPERTY(Transient)
	TMap<FGameplayTag, TObjectPtr<UYCNListData_Base>>TagToDataMap;
public:
	//初始化注册数据
	void InitRegisterData();

	//获取注册的数据列表
	const TArray<UYCNListData_Base*>& GetRegisterDataList()const { return RegisterDataList; }

	//按标签查找数据
	UYCNListData_Base* FindDataByTag(const FGameplayTag& InTag) const;
private:
	//初始化属性列表
	void InitAttributesList();

	//创建
	void Create(UYCNListData_Base* InData, const FName& InDataID, const FText& InDisplayText, const FGameplayTag& InAttributeTag = FGameplayTag());

	//创建文本分组标题
	void CreateTextData(const FName& InDataID, const FText& InDisplayText);

	//创建数值条目
	void CreateValueData(const FName& InDataID, const FGameplayTag& InAttributeTag, const FText& InDisplayText = FText::GetEmpty());

	//创建可加点数值条目
	void CreateModValueData(const FName& InDataID, const FGameplayTag& InAttributeTag, const FText& InDisplayText = FText::GetEmpty());
};
