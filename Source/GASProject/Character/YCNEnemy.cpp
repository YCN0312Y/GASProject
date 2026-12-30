// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "Character/YCNEnemy.h"
#include "Components/SkeletalMeshComponent.h"
#include "GASProject.h"
#include "AbilitySystem/Components/YCNAbilitySystemComponent.h"
#include "AbilitySystem/YCNAttributeSet.h"
#include "Components/WidgetComponent.h"
#include "Components/CapsuleComponent.h"
#include "UI/Widget/YCNWidget_ActivatableWidgetBase.h"
#include "FunctionLibrary/YCNAbilitySystemLibrary.h"
#include "GameplayTag/YCNGameplayTags.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AI/YCNAIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"

AYCNEnemy::AYCNEnemy()
{
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	Weapon->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	AbilitySystemComponent = CreateDefaultSubobject<UYCNAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);

	AttributeSet = CreateDefaultSubobject<UYCNAttributeSet>(TEXT("AttributeSet"));

	HealthBar = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBar"));
	HealthBar->SetupAttachment(GetRootComponent());

	GetCharacterMovement()->bUseControllerDesiredRotation = true;

	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;
}

void AYCNEnemy::BeginPlay()
{
	Super::BeginPlay();

	if (!IsValid(AbilitySystemComponent))return;

	InitAbilityActorInfo();
	if (HasAuthority())
	{
		UYCNAbilitySystemLibrary::GiveStartupAbilities(this, AbilitySystemComponent, CharacterClass);
	}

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

		GetCharacterMovement()->MaxWalkSpeed = bHitReacting ? 0.f : BaseWalkSpeed;
		AbilitySystemComponent->RegisterGameplayTagEvent(YCNGameplayTags::YCN_HitReact, EGameplayTagEventType::NewOrRemoved).AddUObject(
			this, &AYCNEnemy::HitReactTagChanged);

		OnHealthChanged.Broadcast(YCNAS->GetHealth());
		OnMaxHealthChanged.Broadcast(YCNAS->GetMaxHealth());
	}
}

void AYCNEnemy::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!HasAuthority())return;
	YCNAIController = Cast<AYCNAIController>(NewController);

	YCNAIController->GetBlackboardComponent()->InitializeBlackboard(*BehaviorTree->BlackboardAsset);
	YCNAIController->RunBehaviorTree(BehaviorTree);
	//判断角色是否正在受击
	YCNAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"), false);
	//判断敌人是否为远程攻击(Mage法师、Ranger射手、Warrior战士)
	YCNAIController->GetBlackboardComponent()->SetValueAsBool(FName("RangedAttacked"), CharacterClass != ECharacterClass::Warrior);
}

void AYCNEnemy::InitAbilityActorInfo()
{
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	Cast<UYCNAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();
	if (HasAuthority())
	{
		InitializeDefaultAttributes();
	}
}

void AYCNEnemy::InitializeDefaultAttributes() const
{
	if (!IsValid(GetAbilitySystemComponent()))return;

	UYCNAbilitySystemLibrary::InitDefaultAttributes(this, GetAbilitySystemComponent(), CharacterClass, Level);
}

void AYCNEnemy::Death()
{
	SetLifeSpan(LifeSpan);
	if (IsValid(YCNAIController))
	{
		YCNAIController->GetBlackboardComponent()->SetValueAsBool(FName("Death"), true);
	}
	
	Super::Death();
}

void AYCNEnemy::Multicast_Death_Implementation()
{
	//死亡时隐藏头顶血条
	if (IsValid(HealthBar))
	{
		HealthBar->SetVisibility(false);
	}
	Super::Multicast_Death_Implementation();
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

void AYCNEnemy::SetAttackTarget_Implementation(AActor* InAttackTarget)
{
	AttackTarget = InAttackTarget;
}

AActor* AYCNEnemy::GetAttackTarget_Implementation() const
{
	return AttackTarget ? AttackTarget.Get() : nullptr;
}

int32 AYCNEnemy::GetActorLevel()
{
	return Level;
}

void AYCNEnemy::HitReactTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	bHitReacting = NewCount > 0;

	GetCharacterMovement()->MaxWalkSpeed = bHitReacting ? 0.f : BaseWalkSpeed;
	if (YCNAIController && YCNAIController->GetBlackboardComponent())
	{
		YCNAIController->GetBlackboardComponent()->SetValueAsBool(FName("HitReacting"), bHitReacting);
	}
}
