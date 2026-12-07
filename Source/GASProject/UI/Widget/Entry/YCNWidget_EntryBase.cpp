// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/Widget/Entry/YCNWidget_EntryBase.h"
#include "GASProject/UI/Widget/Entry/ListData/YCNListData_Base.h"
#include "CommonTextBlock.h"

void UYCNWidget_EntryBase::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);

	SetEntryDisplayText(CastChecked<UYCNListData_Base>(ListItemObject)->GetDataDisplayText());
}

void UYCNWidget_EntryBase::SetEntryDisplayText(const FText& InText)
{
	if (!IsValid(CommonText_DisplayText))return;

	CommonText_DisplayText->SetText(InText);
}
