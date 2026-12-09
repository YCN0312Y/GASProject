// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/Components/YCNWidget_ListViewBase.h"
#include "GASProject/UI/Widget/Entry/ListData/YCNListData_Base.h"
#include "GASProject/FunctionLibrary/YCNWidgetSystemLibrary.h"
#include "GASProject/UI/Widget/Entry/YCNWidget_EntryBase.h"

UUserWidget& UYCNWidget_ListViewBase::OnGenerateEntryWidgetInternal(UObject* Item, TSubclassOf<UUserWidget> DesiredEntryClass, const TSharedRef<STableViewBase>& OwnerTable)
{
	if (IsDesignTime())
	{
		//如果处于编辑器状态就返回父类
		return Super::OnGenerateEntryWidgetInternal(Item, DesiredEntryClass, OwnerTable);
	}

	UYCNListData_Base* DataObjectItem = Cast<UYCNListData_Base>(Item);
	if (DataObjectItem)
	{
		TSubclassOf<UYCNWidget_EntryBase>FoundWidgetClass = UYCNWidgetSystemLibrary::FindWidgetByData(DataObjectItem);
		return GenerateTypedEntry<UYCNWidget_EntryBase>(FoundWidgetClass, OwnerTable);
	}

	return Super::OnGenerateEntryWidgetInternal(Item, DesiredEntryClass, OwnerTable);
}
