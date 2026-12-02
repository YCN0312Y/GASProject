// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/Widget/YCNWidget_ActivatableWidgetBase.h"

TOptional<FUIInputConfig> UYCNWidget_ActivatableWidgetBase::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::All, EMouseCaptureMode::NoCapture, true);
}

void UYCNWidget_ActivatableWidgetBase::SetWidgetController(UObject* InWidgetController)
{
	WidgetController = InWidgetController;
	WidgetControllerSet();
}