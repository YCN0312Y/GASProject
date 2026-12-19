// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Character/YCNCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GASProject/Gameplay/YCNPlayerState.h"
#include "GASProject/AbilitySystem/Components/YCNAbilitySystemComponent.h"
#include "GASProject/AbilitySystem/YCNAttributeSet.h"
#include "GASProject/Gameplay/YCNHUD.h"
#include "GASProject/Gameplay/YCNPlayerController.h"

AYCNCharacter::AYCNCharacter()
{
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetCapsuleComponent());
	SpringArm->bEnableCameraLag = true;
	SpringArm->bInheritYaw = false;
	SpringArm->bInheritPitch = false;
	SpringArm->bInheritRoll = false;
	SpringArm->TargetArmLength = 800.f;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);

	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);

	GetMesh()->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 400.f, 0.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
	bUseControllerRotationYaw = false;
}

void AYCNCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	InitAbilityActorInfo();

	AddCharacterAbilities();
}

void AYCNCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	InitAbilityActorInfo();
}

void AYCNCharacter::InitAbilityActorInfo()
{
	AYCNPlayerState* YCNPS = GetPlayerState<AYCNPlayerState>();
	if (!YCNPS)return;

	YCNPS->GetAbilitySystemComponent()->InitAbilityActorInfo(YCNPS, this);
	AbilitySystemComponent = YCNPS->GetAbilitySystemComponent();
	AttributeSet = YCNPS->GetAttributeSet();
	//绑定施加效果代理
	Cast<UYCNAbilitySystemComponent>(AbilitySystemComponent)->AbilityActorInfoSet();

	if (AYCNPlayerController* YCNPC = Cast<AYCNPlayerController>(GetController()))
	{
		if (AYCNHUD* YCNHUD = Cast<AYCNHUD>(YCNPC->GetHUD()))
		{
			YCNHUD->InitPlayerUI(YCNPC, YCNPS, AbilitySystemComponent, AttributeSet);
		}
	}
	//服务器负责初始化默认属性
	if (HasAuthority())
	{
		InitializeDefaultAttributes();
	}
	//本地控制的玩家负责初始化UI
	if (AYCNPlayerController* YCNPC = Cast<AYCNPlayerController>(GetController()))
	{
		if (!YCNPC->IsLocalController()) return;

		if (AYCNHUD* YCNHUD = Cast<AYCNHUD>(YCNPC->GetHUD()))
		{
			YCNHUD->InitPlayerUI(YCNPC, YCNPS, AbilitySystemComponent, AttributeSet);
		}
	}
}

int32 AYCNCharacter::GetActorLevel()
{
	const AYCNPlayerState* YCNPS = GetPlayerState<AYCNPlayerState>();
	if (!YCNPS)return 0;

	return YCNPS->GetPlayerLevel();
}
