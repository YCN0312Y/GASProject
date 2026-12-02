// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/Widget/YCNWidget_MainStack.h"

void UYCNWidget_MainStack::AddStackList(FGameplayTag InStackTag, UCommonActivatableWidgetStack* InWidgetStack)
{
	StackList.Add(InStackTag, InWidgetStack);
}

UCommonActivatableWidgetStack* UYCNWidget_MainStack::GetStackByTag(const FGameplayTag& InStackTag)
{
	if (StackList.Contains(InStackTag))
	{
		return StackList.FindRef(InStackTag);
	}
	return nullptr;
}
