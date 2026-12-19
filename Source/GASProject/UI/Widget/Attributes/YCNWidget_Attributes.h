// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GASProject/UI/Widget/YCNWidget_ActivatableWidgetBase.h"
#include "YCNWidget_Attributes.generated.h"

class UYCNWidget_ListViewBase;
class UYCNListData_Register;
class UYCNWidgetData_AttributeMenu;
struct FYCNAttributeInfoEntry;

UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class GASPROJECT_API UYCNWidget_Attributes : public UYCNWidget_ActivatableWidgetBase
{
	GENERATED_BODY()

protected:
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

	virtual void NativeOnWidgetDataSet() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

protected:
	// 列表
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UYCNWidget_ListViewBase> ListView_List;

	// 持有的注册数据
	UPROPERTY(Transient)
	TObjectPtr<UYCNListData_Register> OwningRegisterData;

private:
	//记录已绑定的AttributeMenu WidgetData，便于安全解绑
	TWeakObjectPtr<UYCNWidgetData_AttributeMenu> BoundAttributeMenuData;
private:
	//初始化持有的注册数据
	UYCNListData_Register* InitOwningRegisterData();

	//添加条目到列表
	void AddEntryToList();

	//取消绑定属性菜单数据
	void UnBindOnAttributeInfo();

	UFUNCTION()
	void HandleOnAttributeInfo(const FYCNAttributeInfoEntry& Info);
};
