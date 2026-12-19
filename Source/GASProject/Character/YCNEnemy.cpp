// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Character/YCNEnemy.h"
#include "GASProject/GASProject.h"
#include "GASProject/AbilitySystem/Components/YCNAbilitySystemComponent.h"
#include "GASProject/AbilitySystem/YCNAttributeSet.h"

AYCNEnemy::AYCNEnemy()
{
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	Weapon->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	AbilitySystemComponent = CreateDefaultSubobject<UYCNAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);

	AttributeSet = CreateDefaultSubobject<UYCNAttributeSet>(TEXT("AttributeSet"));
}

void AYCNEnemy::BeginPlay()
{
	Super::BeginPlay();

}

void AYCNEnemy::InitAbilityActorInfo()
{
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	Cast<UYCNAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();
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
