// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GASProject/UI/WidgetController/YCNWidget_Controller.h"
#include "YCNWidgetController_Overlay.generated.h"

struct FOnAttributeChangeData;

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
	//生命值
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChangedDelegate, float, NewHealth);
	UPROPERTY(BlueprintAssignable, Category = "YCN|Attributes")
	FOnHealthChangedDelegate OnHealthChanged;
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMaxHealthChangedDelegate, float, NewMaxHealth);
	UPROPERTY(BlueprintAssignable, Category = "YCN|Attributes")
	FOnMaxHealthChangedDelegate OnMaxHealthChanged;

	//法力值
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnManaChangedDelegate, float, NewMana);
	UPROPERTY(BlueprintAssignable, Category = "YCN|Attributes")
	FOnManaChangedDelegate OnManaChanged;
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMaxManaChangedDelegate, float, NewMaxMana);
	UPROPERTY(BlueprintAssignable, Category = "YCN|Attributes")
	FOnMaxManaChangedDelegate OnMaxManaChanged;

protected:
	void HealthChanged(const FOnAttributeChangeData& InData)const;
	void MaxHealthChanged(const FOnAttributeChangeData& InData)const;
	void ManaChanged(const FOnAttributeChangeData& InData)const;
	void MaxManaChanged(const FOnAttributeChangeData& InData)const;
};
