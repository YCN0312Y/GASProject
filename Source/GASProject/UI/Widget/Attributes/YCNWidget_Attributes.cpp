// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/Widget/Attributes/YCNWidget_Attributes.h"
#include "GASProject/UI/Widget/Entry/ListData/YCNListData_Register.h"
#include "GASProject/UI/Components/YCNWidget_ListViewBase.h"
#include "GASProject/UI/Widget/Entry/ListData/YCNListData_Base.h"

void UYCNWidget_Attributes::NativeConstruct()
{
	Super::NativeConstruct();

	AddEntryToList();
}

UYCNListData_Register* UYCNWidget_Attributes::InitOwningRegisterData()
{
	if (IsValid(OwningRegisterData)) return OwningRegisterData;

	OwningRegisterData = NewObject<UYCNListData_Register>(this);
	OwningRegisterData->InitRegisterData();

	return OwningRegisterData;
}

void UYCNWidget_Attributes::AddEntryToList()
{
	if (!IsValid(InitOwningRegisterData()) || !IsValid(ListView_List))return;

	const TArray<UYCNListData_Base*>& RegisterDataList = OwningRegisterData->GetRegisterDataList();
	if (RegisterDataList.IsEmpty())return;

	ListView_List->SetListItems<UYCNListData_Base*>(RegisterDataList);
	ListView_List->SetEntrySpacing(5.f);
}
