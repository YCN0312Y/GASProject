// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "YCNWidget_ActivatableWidgetBase.generated.h"

UCLASS()
class GASPROJECT_API UYCNWidget_ActivatableWidgetBase : public UCommonActivatableWidget
{
	GENERATED_BODY()

protected:
	//控件控制器
	UPROPERTY(Transient, BlueprintReadOnly, Category = "YCN|Widget")
	TObjectPtr<UObject> WidgetController;

protected:
	//控件控制器设置
	UFUNCTION(BlueprintImplementableEvent, Category = "YCN|Widget")
	void WidgetControllerSet();

public:
	//设置控件控制器
	UFUNCTION(BlueprintCallable, Category = "YCN|Widget")
	void SetWidgetController(UObject* InWidgetController);
	
};
