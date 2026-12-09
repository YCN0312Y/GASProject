// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/Widget/Entry/YCNWidget_Emtry_ModValue.h"
#include "GASProject/UI/Widget/Entry/ListData/YCNListData_Base.h"
#include "CommonNumericTextBlock.h"

void UYCNWidget_Emtry_ModValue::HandleOnListDataUpdated(UYCNListData_Base* InData)
{
	Super::HandleOnListDataUpdated(InData);

	if (IsValid(CommonNumeric_Value) && IsValid(InData))
	{
		CommonNumeric_Value->SetCurrentValue(InData->GetDataValue());
	}
}
