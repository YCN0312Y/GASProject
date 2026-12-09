// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "YCNWidget_EntryBase.generated.h"

class UCommonTextBlock;
class UYCNListData_Base;

struct FYCNAttributeInfoEntry;

UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class GASPROJECT_API UYCNWidget_EntryBase : public UCommonUserWidget, public IUserObjectListEntry
{
	GENERATED_BODY()
	
protected:
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;
	virtual void NativeOnEntryReleased() override;
	virtual void NativeDestruct() override;

	//子类重写此函数刷新各自额外的控件（如数值）
	virtual void HandleOnListDataUpdated(UYCNListData_Base* InData) {};

	void UnbindOnListDataUpdated();

protected:
	//缓存列表数据
	TWeakObjectPtr<UYCNListData_Base> CachedListData;

private:
	//显示名称
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	TObjectPtr<UCommonTextBlock> CommonText_DisplayText;

public:
	void SetEntryDisplayText(const FText& InText);
};
