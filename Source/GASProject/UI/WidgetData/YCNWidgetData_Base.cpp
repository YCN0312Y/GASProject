// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/WidgetData/YCNWidgetData_Base.h"

void UYCNWidgetData_Base::SetWidgetControllerParams(const FWidgetControllerParams& InParams)
{
	YCNPlayerController = InParams.YCNPlayerController;
	YCNPlayerState = InParams.YCNPlayerState;
	AbilitySystemComponent = InParams.AbilitySystemComponent;
	AttributeSet = InParams.AttributeSet;
}

void UYCNWidgetData_Base::BroadcastInitialValues()
{

}

void UYCNWidgetData_Base::BindCallbacksToDependencies()
{

}
