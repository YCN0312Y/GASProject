// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/Animation/YCNAnimInstanceBase.h"
#include "GASProject/Character/YCNCharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"

void UYCNAnimInstanceBase::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	if (!TryGetPawnOwner())return;

	YCNCharacter = Cast<AYCNCharacterBase>(TryGetPawnOwner());
	if (!YCNCharacter || !IsValid(YCNCharacter->GetCharacterMovement()))return;
	CharacterMovement = YCNCharacter->GetCharacterMovement();
	if (!IsValid(CharacterMovement))return;

}

void UYCNAnimInstanceBase::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!YCNCharacter || !IsValid(CharacterMovement))return;
	Speed = CharacterMovement->Velocity.Size2D();
	bShouldMove = Speed > 3.f;
}
