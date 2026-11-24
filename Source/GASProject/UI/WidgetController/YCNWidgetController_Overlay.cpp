// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/WidgetController/YCNWidgetController_Overlay.h"
#include "GASProject/AbilitySystem/YCNAttributeSet.h"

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

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		YCNAS->GetHealthAttribute()).AddUObject(this, &UYCNWidgetController_Overlay::HealthChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		YCNAS->GetMaxHealthAttribute()).AddUObject(this, &UYCNWidgetController_Overlay::MaxHealthChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		YCNAS->GetManaAttribute()).AddUObject(this, &UYCNWidgetController_Overlay::ManaChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		YCNAS->GetMaxManaAttribute()).AddUObject(this, &UYCNWidgetController_Overlay::MaxManaChanged);
}

void UYCNWidgetController_Overlay::HealthChanged(const FOnAttributeChangeData& InData)const
{
	OnHealthChanged.Broadcast(InData.NewValue);
}

void UYCNWidgetController_Overlay::MaxHealthChanged(const FOnAttributeChangeData& InData)const
{
	OnMaxHealthChanged.Broadcast(InData.NewValue);
}

void UYCNWidgetController_Overlay::ManaChanged(const FOnAttributeChangeData& InData) const
{
	OnManaChanged.Broadcast(InData.NewValue);
}

void UYCNWidgetController_Overlay::MaxManaChanged(const FOnAttributeChangeData& InData) const
{
	OnMaxManaChanged.Broadcast(InData.NewValue);
}
