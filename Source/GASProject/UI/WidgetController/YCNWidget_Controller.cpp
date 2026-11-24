// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/WidgetController/YCNWidget_Controller.h"

void UYCNWidget_Controller::SetWidgetControllerParams(const FWidgetControllerParams& InParams)
{
	YCNPlayerController = InParams.YCNPlayerController;
	YCNPlayerState = InParams.YCNPlayerState;
	AbilitySystemComponent = InParams.AbilitySystemComponent;
	AttributeSet = InParams.AttributeSet;
}

void UYCNWidget_Controller::BroadcastInitialValues()
{

}

void UYCNWidget_Controller::BindCallbacksToDependencies()
{

}
