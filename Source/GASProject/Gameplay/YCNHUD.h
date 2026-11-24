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
class UYCNWidgetController_Overlay;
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
	TObjectPtr<UYCNWidgetController_Overlay> ControllerOverlay;
	
	UPROPERTY(EditDefaultsOnly, Category = "YCN|Widget")
	TSubclassOf<UYCNWidgetController_Overlay>ControllerOverlayClass;

public:
	//初始化玩家UI
	void InitPlayerUI(AYCNPlayerController* InPC, AYCNPlayerState* InPS, UAbilitySystemComponent* InASC, UAttributeSet* InAS);
	
	UYCNWidgetController_Overlay* GetControllerOverlay(const FWidgetControllerParams& WCParams);
};
