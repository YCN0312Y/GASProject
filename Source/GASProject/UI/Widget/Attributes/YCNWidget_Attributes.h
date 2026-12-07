// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GASProject/UI/Widget/YCNWidget_ActivatableWidgetBase.h"
#include "YCNWidget_Attributes.generated.h"

class UYCNWidget_ListViewBase;
class UYCNListData_Register;

UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class GASPROJECT_API UYCNWidget_Attributes : public UYCNWidget_ActivatableWidgetBase
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	
protected:
	//列表
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UYCNWidget_ListViewBase>ListView_List;

	//持有的注册数据
	UPROPERTY(Transient)
	TObjectPtr<UYCNListData_Register>OwningRegisterData;

private:
	UYCNListData_Register* InitOwningRegisterData();

	void AddEntryToList();
};
