// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GASProject/UI/WidgetData/YCNWidgetData_Base.h"
#include "YCNWidgetData_AttributeMenu.generated.h"

struct FYCNAttributeInfoEntry;

class UYCNAttributeInfoDataAsset;

UCLASS(BlueprintType, Blueprintable)
class GASPROJECT_API UYCNWidgetData_AttributeMenu : public UYCNWidgetData_Base
{
	GENERATED_BODY()

public:
	//发送初始值
	virtual void BroadcastInitialValues()override;

	//将回调绑定到依赖项
	virtual void BindCallbacksToDependencies()override;

public:
	//属性信息
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAttributeInfoDelegate, const FYCNAttributeInfoEntry&, Info);
	UPROPERTY(BlueprintAssignable, Category = "YCN|AttributeMenu")
	FOnAttributeInfoDelegate OnAttributeInfo;

protected:
	UPROPERTY(EditAnywhere, Category = "YCN|AttributeMenu")
	TObjectPtr<UYCNAttributeInfoDataAsset>AttributeInfo;

private:
	void BroadcastAttributeInfo(const FGameplayTag& Tag, const FGameplayAttribute& Attr);
};
