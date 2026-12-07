// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GASProject/UI/Widget/Entry/YCNWidget_EntryBase.h"
#include "YCNWidget_Entry_Value.generated.h"

class UCommonNumericTextBlock;

UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class GASPROJECT_API UYCNWidget_Entry_Value : public UYCNWidget_EntryBase
{
	GENERATED_BODY()
	
protected:
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject)override;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonNumericTextBlock>CommonNumeric_Value;
};
