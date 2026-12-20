// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "UI/Widget/Entry/ListData/YCNListData_Base.h"
#include "AbilitySystem/DataAsset/YCNAttributeInfoDataAsset.h"

void UYCNListData_Base::UpdateFromAttributeInfo(const FYCNAttributeInfoEntry& InInfo)
{
	if (!InInfo.AttributeName.IsEmpty())
	{
		DataDisplayText = InInfo.AttributeName;
	}
	DataDescription = InInfo.AttributeDesription;
	DataValue = InInfo.AttributeValue;

	OnListDataUpdated.Broadcast(this);
}
