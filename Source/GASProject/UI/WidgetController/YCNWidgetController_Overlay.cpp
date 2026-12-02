// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/WidgetController/YCNWidgetController_Overlay.h"
#include "GASProject/AbilitySystem/YCNAttributeSet.h"
#include "GASProject/Components/YCNAbilitySystemComponent.h"

#include "GASProject/DebugHelpper/YCNDebugHelpper.h"

void UYCNWidgetController_Overlay::BroadcastInitialValues()
{
	const UYCNAttributeSet* YCNAS = CastChecked<UYCNAttributeSet>(AttributeSet);

	OnHealthChanged.Broadcast(YCNAS->GetHealth());
	OnMaxHealthChanged.Broadcast(YCNAS->GetMaxHealth());
	OnManaChanged.Broadcast(YCNAS->GetMana());
	OnMaxManaChanged.Broadcast(YCNAS->GetMaxMana());

}

void UYCNWidgetController_Overlay::BindCallbacksToDependencies()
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

void UYCNWidgetController_Overlay::AttributesChangedCallback(const FGameplayAttribute& InAttribute, FOnAttributeChangedDelegate& InOnAttributeChanged)
{
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(InAttribute).AddWeakLambda(this, 
			[&InOnAttributeChanged](const FOnAttributeChangeData& InData)
			{
				InOnAttributeChanged.Broadcast(InData.NewValue);
			});
}
