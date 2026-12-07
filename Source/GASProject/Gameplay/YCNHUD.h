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

struct FWidgetControllerParams;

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
	
	UPROPERTY(Transient)
	TObjectPtr<UYCNWidgetData_HUD> WidgetData_HUD;
	
	UPROPERTY(EditDefaultsOnly, Category = "YCN|Widget")
	TSubclassOf<UYCNWidgetData_HUD>WidgetData_HUDClass;

public:
	//初始化玩家UI
	void InitPlayerUI(AYCNPlayerController* InPC, AYCNPlayerState* InPS, UAbilitySystemComponent* InASC, UAttributeSet* InAS);
	
	UYCNWidgetData_HUD* GetControllerOverlay(const FWidgetControllerParams& WCParams);
};
