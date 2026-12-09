// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/Widget/Entry/YCNWidget_Entry_Value.h"
#include "GASProject/UI/Widget/Entry/ListData/YCNListData_Base.h"
#include "CommonNumericTextBlock.h"

void UYCNWidget_Entry_Value::HandleOnListDataUpdated(UYCNListData_Base* InData)
{
	Super::HandleOnListDataUpdated(InData);

	if (IsValid(CommonNumeric_Value) && IsValid(InData))
	{
		CommonNumeric_Value->SetCurrentValue(InData->GetDataValue());
	}
}