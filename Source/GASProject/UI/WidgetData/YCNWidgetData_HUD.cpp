// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/WidgetData/YCNWidgetData_HUD.h"
#include "GASProject/AbilitySystem/YCNAttributeSet.h"
#include "GASProject/AbilitySystem/Components/YCNAbilitySystemComponent.h"

#include "GASProject/DebugHelpper/YCNDebugHelpper.h"

void UYCNWidgetData_HUD::BroadcastInitialValues()
{
	const UYCNAttributeSet* YCNAS = CastChecked<UYCNAttributeSet>(AttributeSet);

	OnHealthChanged.Broadcast(YCNAS->GetHealth());
	OnMaxHealthChanged.Broadcast(YCNAS->GetMaxHealth());
	OnManaChanged.Broadcast(YCNAS->GetMana());
	OnMaxManaChanged.Broadcast(YCNAS->GetMaxMana());

}

void UYCNWidgetData_HUD::BindCallbacksToDependencies()
{
	const UYCNAttributeSet* YCNAS = CastChecked<UYCNAttributeSet>(AttributeSet);

	//生命值
	AttributesChangedCallback(YCNAS->GetHealthAttribute(), OnHealthChanged);
	AttributesChangedCallback(YCNAS->GetMaxHealthAttribute(), OnMaxHealthChanged);
	//法力值
	AttributesChangedCallback(YCNAS->GetManaAttribute(), OnManaChanged);
	AttributesChangedCallback(YCNAS->GetMaxManaAttribute(), OnMaxManaChanged);

	Cast<UYCNAbilitySystemComponent>(AbilitySystemComponent)->OnEffectAssetTags.AddLambda(
		[this](const FGameplayTagContainer& InAssetTags)
		{
			if (!IsValid(MessageWidgetDataTable))return;

			for (const FGameplayTag& Tag : InAssetTags)
			{
				if (Tag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("YCN.Message"))))
				{
					FUIWidgetRow* Row = GetDataTableRowByTag<FUIWidgetRow>(MessageWidgetDataTable, Tag);
					OnMessageWidgetRowDelegate.Broadcast(*Row);
				}
			}
		});
}

void UYCNWidgetData_HUD::AttributesChangedCallback(const FGameplayAttribute& InAttribute, FOnAttributeChangedDelegate& InOnAttributeChanged)
{
	if (!IsValid(AbilitySystemComponent)) return;

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(InAttribute).AddWeakLambda(this,
			[this, &InOnAttributeChanged](const FOnAttributeChangeData& InData)
			{
				if (!IsValid(AbilitySystemComponent)) return;
				//获取属性实际的当前值
				const float CurrentValue = AbilitySystemComponent->GetNumericAttribute(InData.Attribute);
				//广播给UI
				InOnAttributeChanged.Broadcast(CurrentValue);
			});
}
