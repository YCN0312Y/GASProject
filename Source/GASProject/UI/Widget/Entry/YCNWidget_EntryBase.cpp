// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/Widget/Entry/YCNWidget_EntryBase.h"
#include "GASProject/UI/Widget/Entry/ListData/YCNListData_Base.h"
#include "CommonTextBlock.h"

void UYCNWidget_EntryBase::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);

	UnbindOnListDataUpdated();

	if (UYCNListData_Base* ListData = Cast<UYCNListData_Base>(ListItemObject))
	{
		CachedListData = ListData;
		ListData->OnListDataUpdated.AddUObject(this, &ThisClass::HandleOnListDataUpdated);
		SetEntryDisplayText(ListData->GetDataDisplayText());//设置条目信息
		HandleOnListDataUpdated(ListData);
	}
}

void UYCNWidget_EntryBase::NativeOnEntryReleased()
{
	UnbindOnListDataUpdated();

	IUserObjectListEntry::NativeOnEntryReleased();
}

void UYCNWidget_EntryBase::NativeDestruct()
{
	UnbindOnListDataUpdated();

	Super::NativeDestruct();
}

void UYCNWidget_EntryBase::UnbindOnListDataUpdated()
{
	if (CachedListData.IsValid())
	{
		CachedListData->OnListDataUpdated.RemoveAll(this);
		CachedListData.Reset();
	}
}

void UYCNWidget_EntryBase::SetEntryDisplayText(const FText& InText)
{
	if (!IsValid(CommonText_DisplayText)) return;

	CommonText_DisplayText->SetText(InText);
}