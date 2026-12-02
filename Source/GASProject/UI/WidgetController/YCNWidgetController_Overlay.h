// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GASProject/UI/WidgetController/YCNWidget_Controller.h"
#include "Engine/DataTable.h"
#include "YCNWidgetController_Overlay.generated.h"

class UYCNWidget_ActivatableWidgetBase;

struct FOnAttributeChangeData;
struct FGameplayAttribute;

USTRUCT(BlueprintType)
struct FUIWidgetRow : public FTableRowBase
{
	GENERATED_BODY()

	//消息标签
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag MessageTag = FGameplayTag();

	//消息
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FText Message = FText::GetEmpty();

	//消息控件
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSoftClassPtr<UYCNWidget_ActivatableWidgetBase>MessageWidget;

	//图标
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSoftObjectPtr<UTexture2D>Image = nullptr;
};

UCLASS(BlueprintType, Blueprintable)
class GASPROJECT_API UYCNWidgetController_Overlay : public UYCNWidget_Controller
{
	GENERATED_BODY()

public:
	//发送初始值
	virtual void BroadcastInitialValues()override;

	//将回调绑定到依赖项
	virtual void BindCallbacksToDependencies()override;
	
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMessageWidgetRowDelegate, FUIWidgetRow, InRow);
	UPROPERTY(BlueprintAssignable, Category = "YCN|Attributes")
	FOnMessageWidgetRowDelegate OnMessageWidgetRowDelegate;

	//生命值
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAttributeChangedDelegate, float, NewValue);

	UPROPERTY(BlueprintAssignable, Category = "YCN|Attributes")
	FOnAttributeChangedDelegate OnHealthChanged;
	UPROPERTY(BlueprintAssignable, Category = "YCN|Attributes")
	FOnAttributeChangedDelegate OnMaxHealthChanged;

	//法力值
	UPROPERTY(BlueprintAssignable, Category = "YCN|Attributes")
	FOnAttributeChangedDelegate OnManaChanged;
	UPROPERTY(BlueprintAssignable, Category = "YCN|Attributes")
	FOnAttributeChangedDelegate OnMaxManaChanged;

protected:
	//消息空间数据表
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN Widget Data")
	TObjectPtr<UDataTable>MessageWidgetDataTable;

protected:
	//根据标签获取数据表行
	template<typename T>
	T* GetDataTableRowByTag(UDataTable* InDataTable, const FGameplayTag& InTag)
	{
		return InDataTable->FindRow<T>(InTag.GetTagName(), TEXT(""));
	}

private:
	void AttributesChangedCallback(const FGameplayAttribute& InAttribute, FOnAttributeChangedDelegate& InOnAttributeChanged);
};
