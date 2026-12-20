// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "Character/YCNEnemy.h"
#include "GASProject.h"
#include "AbilitySystem/Components/YCNAbilitySystemComponent.h"
#include "AbilitySystem/YCNAttributeSet.h"
#include "Components/WidgetComponent.h"
#include "Components/CapsuleComponent.h"
#include "UI/Widget/YCNWidget_ActivatableWidgetBase.h"
#include "FunctionLibrary/YCNAbilitySystemLibrary.h"

AYCNEnemy::AYCNEnemy()
{
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	Weapon->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	AbilitySystemComponent = CreateDefaultSubobject<UYCNAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);

	AttributeSet = CreateDefaultSubobject<UYCNAttributeSet>(TEXT("AttributeSet"));

	HealthBar = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBar"));
	HealthBar->SetupAttachment(GetRootComponent());
}

void AYCNEnemy::BeginPlay()
{
	Super::BeginPlay();

	InitAbilityActorInfo();

	if (UYCNWidget_ActivatableWidgetBase* HealthWidget = Cast<UYCNWidget_ActivatableWidgetBase>(HealthBar->GetUserWidgetObject()))
	{
		HealthWidget->SetWidgetData(this);
	}

	if (UYCNAttributeSet* YCNAS = Cast<UYCNAttributeSet>(AttributeSet))
	{
		//值更新时就执行更新代理
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(YCNAS->GetHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& InData)
			{
				OnHealthChanged.Broadcast(InData.NewValue);
			});
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(YCNAS->GetMaxHealthAttribute()).AddLambda(
			[this](const FOnAttributeChangeData& InData)
			{
				OnMaxHealthChanged.Broadcast(InData.NewValue);
			});
		OnHealthChanged.Broadcast(YCNAS->GetHealth());
		OnMaxHealthChanged.Broadcast(YCNAS->GetMaxHealth());
	}
}

void AYCNEnemy::InitAbilityActorInfo()
{
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	Cast<UYCNAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();
	InitializeDefaultAttributes();
}

void AYCNEnemy::InitializeDefaultAttributes() const
{
	if (!IsValid(GetAbilitySystemComponent()))return;

	UYCNAbilitySystemLibrary::InitEnemyDefaultAttributes(this, GetAbilitySystemComponent(), CharacterClass, Level);
}

void AYCNEnemy::HighLightActor()
{
	if (!GetMesh() || !IsValid(Weapon))return;

	GetMesh()->SetRenderCustomDepth(true);
	GetMesh()->SetCustomDepthStencilValue(CUSTOM_DEPTH_RED);
	Weapon->SetRenderCustomDepth(true);
	Weapon->SetCustomDepthStencilValue(CUSTOM_DEPTH_RED);
}

void AYCNEnemy::UnHighLightActor()
{
	if (!GetMesh() || !IsValid(Weapon))return;

	GetMesh()->SetRenderCustomDepth(false);
	Weapon->SetRenderCustomDepth(false);
}

int32 AYCNEnemy::GetActorLevel()
{
	return Level;
}
