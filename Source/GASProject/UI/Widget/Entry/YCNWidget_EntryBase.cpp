// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "UI/Widget/Entry/YCNWidget_EntryBase.h"
#include "UI/Widget/Entry/ListData/YCNListData_Base.h"
#include "CommonTextBlock.h"

void UYCNWidget_EntryBase::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);

	UnbindOnListDataUpdated();

	if (UYCNListData_Base* ListData = Cast<UYCNListData_Base>(ListItemObject))
	{
		CachedListData = ListData;

		//绑定数据更新代理
		ListData->OnListDataUpdated.AddUObject(this, &ThisClass::HandleOnListDataUpdated);
		//初始化条目数据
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

void UYCNWidget_EntryBase::HandleOnListDataUpdated(UYCNListData_Base* InData)
{
	if (!IsValid(InData)) return;

	//更新条目显示名称
	SetEntryDisplayText(InData->GetDataDisplayText());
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