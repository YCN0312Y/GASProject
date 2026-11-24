// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "YCNWidget_Controller.generated.h"

class UAttributeSet;
class UAbilitySystemComponent;
class AYCNPlayerState;
class AYCNPlayerController;

USTRUCT(BlueprintType)
struct FWidgetControllerParams
{
	GENERATED_BODY()

	FWidgetControllerParams() {}
	
	FWidgetControllerParams(AYCNPlayerController* InPC,AYCNPlayerState* InPS,UAbilitySystemComponent* InASC, UAttributeSet* InAS)
	:YCNPlayerController(InPC),
	YCNPlayerState(InPS),
	AbilitySystemComponent(InASC),
	AttributeSet(InAS){}

	//控制器
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<AYCNPlayerController>YCNPlayerController = nullptr;

	//玩家状态
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<AYCNPlayerState>YCNPlayerState = nullptr;

	//能力系统组件
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UAbilitySystemComponent>AbilitySystemComponent = nullptr;

	//属性集
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UAttributeSet>AttributeSet = nullptr;
};

UCLASS()
class GASPROJECT_API UYCNWidget_Controller : public UObject
{
	GENERATED_BODY()
	
protected:
	//控制器
	UPROPERTY(BlueprintReadOnly, Category = "YCN|WidgetController")
	TObjectPtr<AYCNPlayerController>YCNPlayerController;

	//玩家状态
	UPROPERTY(BlueprintReadOnly, Category = "YCN|WidgetController")
	TObjectPtr<AYCNPlayerState>YCNPlayerState;

	//能力系统组件
	UPROPERTY(BlueprintReadOnly, Category = "YCN|WidgetController")
	TObjectPtr<UAbilitySystemComponent>AbilitySystemComponent;

	//属性集
	UPROPERTY(BlueprintReadOnly, Category = "YCN|WidgetController")
	TObjectPtr<UAttributeSet>AttributeSet;

public:
	UFUNCTION(BlueprintCallable, Category = "YCN|Widget Controller")
	void SetWidgetControllerParams(const FWidgetControllerParams& InParams);

	//发送初始值
	virtual void BroadcastInitialValues();

	//将回调绑定到依赖项
	virtual void BindCallbacksToDependencies();
};
