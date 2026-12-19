// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "GASProject/Input/DataAsset/YCNInputConfigDataAsset.h"
#include "YCNInputComponent.generated.h"

UCLASS()
class GASPROJECT_API UYCNInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()

public:
	//绑定能力操作
	template<typename UserClass, typename PressedFuncType, typename ReleasedFuncType, typename HeldFuncType>
	void BindAbilityActions(const UYCNInputConfigDataAsset* InInpuConfig, UserClass* Object,
		PressedFuncType PressedFunc, ReleasedFuncType ReleasedFunc, HeldFuncType HeldFunc)
	{
		if (!IsValid(InInpuConfig))return;

		for (const FYCNInputAction& Action : InInpuConfig->AbilityInputActions)
		{
			if (IsValid(Action.InputAction) && Action.InputTag.IsValid())
			{
				if (PressedFunc)
				{
					BindAction(Action.InputAction, ETriggerEvent::Started, Object, PressedFunc, Action.InputTag);
				}
				if (ReleasedFunc)
				{
					BindAction(Action.InputAction, ETriggerEvent::Completed, Object, ReleasedFunc, Action.InputTag);
				}
				if (HeldFunc)
				{
					BindAction(Action.InputAction, ETriggerEvent::Triggered, Object, HeldFunc, Action.InputTag);
				}
			}
		}
	}
	
};
