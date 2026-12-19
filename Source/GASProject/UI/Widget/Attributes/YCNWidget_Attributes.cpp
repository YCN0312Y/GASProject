// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/Widget/Attributes/YCNWidget_Attributes.h"
#include "GASProject/UI/Widget/Entry/ListData/YCNListData_Register.h"
#include "GASProject/UI/Components/YCNWidget_ListViewBase.h"
#include "GASProject/UI/Widget/Entry/ListData/YCNListData_Base.h"
#include "GASProject/UI/WidgetData/YCNWidgetData_AttributeMenu.h"
#include "GASProject/AbilitySystem/DataAsset/YCNAttributeInfoDataAsset.h"

TOptional<FUIInputConfig> UYCNWidget_Attributes::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture, true);
}

void UYCNWidget_Attributes::NativeOnWidgetDataSet()
{
	Super::NativeOnWidgetDataSet();

	//初始化持有的注册数据
	InitOwningRegisterData();

	//移除绑定
	UnBindOnAttributeInfo();
	if (UYCNWidgetData_AttributeMenu* MenuData = Cast<UYCNWidgetData_AttributeMenu>(WidgetData))
	{
		MenuData->OnAttributeInfo.AddUniqueDynamic(this, &ThisClass::HandleOnAttributeInfo);
		BoundAttributeMenuData = MenuData;
	}
}

void UYCNWidget_Attributes::NativeConstruct()
{
	Super::NativeConstruct();

	AddEntryToList();
}

void UYCNWidget_Attributes::NativeDestruct()
{
	UnBindOnAttributeInfo();

	Super::NativeDestruct();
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
	if (!IsValid(InitOwningRegisterData()) || !IsValid(ListView_List)) return;

	if (ListView_List->GetNumItems() > 0) return;

	const TArray<UYCNListData_Base*>& RegisterDataList = OwningRegisterData->GetRegisterDataList();
	if (RegisterDataList.IsEmpty()) return;

	ListView_List->SetListItems(RegisterDataList);
}

void UYCNWidget_Attributes::UnBindOnAttributeInfo()
{
	if (BoundAttributeMenuData.IsValid())
	{
		BoundAttributeMenuData->OnAttributeInfo.RemoveDynamic(this, &ThisClass::HandleOnAttributeInfo);
		BoundAttributeMenuData.Reset();
	}
}

void UYCNWidget_Attributes::HandleOnAttributeInfo(const FYCNAttributeInfoEntry& Info)
{
	if (!IsValid(InitOwningRegisterData())) return;

	if (UYCNListData_Base* FoundData = OwningRegisterData->FindDataByTag(Info.AttributeTag))
	{
		FoundData->UpdateFromAttributeInfo(Info);
	}
}