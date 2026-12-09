// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/WidgetData/YCNWidgetData_AttributeMenu.h"
#include "GASProject/AbilitySystem/YCNAttributeSet.h"
#include "GASProject/AbilitySystem/DataAsset/YCNAttributeInfoDataAsset.h"
#include "GASProject/GameplayTag/YCNGameplayTags.h"

void UYCNWidgetData_AttributeMenu::BroadcastInitialValues()
{
	if (!IsValid(AttributeInfo)) return;

	UYCNAttributeSet* YCNAS = CastChecked<UYCNAttributeSet>(AttributeSet);
	for (const auto& Pair : YCNAS->TagsToAttributes)
	{
		BroadcastAttributeInfo(Pair.Key, Pair.Value);
	}
}

void UYCNWidgetData_AttributeMenu::BindCallbacksToDependencies()
{
	if (!IsValid(AttributeInfo)) return;

	UYCNAttributeSet* YCNAS = CastChecked<UYCNAttributeSet>(AttributeSet);
	for (const auto& Pair : YCNAS->TagsToAttributes)
	{
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Pair.Value).AddWeakLambda(this,
			[this, Pair](const FOnAttributeChangeData& Data)
			{
				BroadcastAttributeInfo(Pair.Key, Pair.Value);
			});
	}
}

void UYCNWidgetData_AttributeMenu::BroadcastAttributeInfo(const FGameplayTag& Tag, const FGameplayAttribute& Attr)
{
	if (!IsValid(AttributeInfo)) return;

	FYCNAttributeInfoEntry Info = AttributeInfo->FindAttributeInfoForTag(Tag);
	Info.AttributeValue = Attr.GetNumericValue(AttributeSet);
	OnAttributeInfo.Broadcast(Info);
}
