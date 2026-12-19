// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/Widget/YCNWidget_ActivatableWidgetBase.h"

TOptional<FUIInputConfig> UYCNWidget_ActivatableWidgetBase::GetDesiredInputConfig() const
{
	TOptional<FUIInputConfig> BPConfig = Super::GetDesiredInputConfig();
	if (BPConfig.IsSet())
	{
		return BPConfig;
	}

	return FUIInputConfig(ECommonInputMode::All, EMouseCaptureMode::CaptureDuringMouseDown, false);
}

void UYCNWidget_ActivatableWidgetBase::SetWidgetData(UObject* InWidgetData)
{
	WidgetData = InWidgetData;
	NativeOnWidgetDataSet();
	WidgetDataSet();
}