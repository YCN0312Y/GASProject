// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GASProject/UI/Widget/Entry/YCNWidget_EntryBase.h"
#include "YCNWidget_Emtry_ModValue.generated.h"

class UYCNWidget_ButtonBase;
class UCommonNumericTextBlock;

UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class GASPROJECT_API UYCNWidget_Emtry_ModValue : public UYCNWidget_EntryBase
{
	GENERATED_BODY()

protected:
	virtual void HandleOnListDataUpdated(UYCNListData_Base* InData) override;

protected:
	//加属性值按钮
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UYCNWidget_ButtonBase>CommonButton_Add;
	//属性值
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonNumericTextBlock> CommonNumeric_Value;
};
