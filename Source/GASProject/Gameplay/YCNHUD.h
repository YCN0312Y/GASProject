// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "YCNHUD.generated.h"

class UAttributeSet;
class UAbilitySystemComponent;
class AYCNPlayerState;
class AYCNPlayerController;
class UYCNWidget_UserWidgetBase;
class UYCNWidgetData_HUD;
class UYCNWidget_MainStack;
class UYCNWidgetManagerSubsystem;
class UYCNWidgetData_AttributeMenu;

struct FWidgetDataParams;

UCLASS()
class GASPROJECT_API AYCNHUD : public AHUD
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	//主堆栈控件
	UPROPERTY(Transient)
	TObjectPtr<UYCNWidget_MainStack> MainStackWidget;

	//主堆栈控件类
	UPROPERTY(EditDefaultsOnly, Category = "YCN|Widget")
	TSubclassOf<UYCNWidget_MainStack>MainStackClass;
	
	/* 控件数据 */
	//HUD
	UPROPERTY(Transient)
	TObjectPtr<UYCNWidgetData_HUD> WidgetData_HUD;
	UPROPERTY(EditDefaultsOnly, Category = "YCN|Widget")
	TSubclassOf<UYCNWidgetData_HUD>WidgetData_HUDClass;

	//属性菜单
	UPROPERTY(Transient)
	TObjectPtr<UYCNWidgetData_AttributeMenu>WidgetData_AttributeMenu;
	UPROPERTY(EditDefaultsOnly, Category = "YCN|Widget")
	TSubclassOf<UYCNWidgetData_AttributeMenu>WidgetData_AttributeMenuClass;

public:
	//初始化玩家UI
	void InitPlayerUI(AYCNPlayerController* InPC, AYCNPlayerState* InPS, UAbilitySystemComponent* InASC, UAttributeSet* InAS);
	
	UYCNWidgetData_HUD* GetWidgetDataHUD(const FWidgetDataParams& WDParams);

	UYCNWidgetData_AttributeMenu* GetWidgetDataAttributeMenu(const FWidgetDataParams& WDParams);
};
