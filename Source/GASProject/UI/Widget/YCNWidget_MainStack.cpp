// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/Widget/YCNWidget_MainStack.h"
#include "GASProject/Gameplay/YCNPlayerController.h"

void UYCNWidget_MainStack::AddStackList(FGameplayTag InStackTag, UCommonActivatableWidgetStack* InWidgetStack)
{
	StackList.Add(InStackTag, InWidgetStack);
}

AYCNPlayerController* UYCNWidget_MainStack::GetOwningPC() const
{
	AYCNPlayerController* YCNPC = Cast<AYCNPlayerController>(GetOwningPlayer());
	if (YCNPC)
	{
		return YCNPC;
	}
	return nullptr;
}

UCommonActivatableWidgetStack* UYCNWidget_MainStack::GetStackByTag(const FGameplayTag& InStackTag)
{
	if (StackList.Contains(InStackTag))
	{
		return StackList.FindRef(InStackTag);
	}
	return nullptr;
}
