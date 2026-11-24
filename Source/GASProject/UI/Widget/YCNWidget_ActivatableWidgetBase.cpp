// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/Widget/YCNWidget_ActivatableWidgetBase.h"

void UYCNWidget_ActivatableWidgetBase::SetWidgetController(UObject* InWidgetController)
{
	WidgetController = InWidgetController;
	WidgetControllerSet();
}
