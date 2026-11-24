// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "YCNAnimInstanceBase.generated.h"

class AYCNCharacterBase;
class UCharacterMovementComponent;

UCLASS()
class GASPROJECT_API UYCNAnimInstanceBase : public UAnimInstance
{
	GENERATED_BODY()
	
protected:
	//初始化动画
	virtual void NativeInitializeAnimation()override;

	//更新动画
	virtual void NativeUpdateAnimation(float DeltaSeconds)override;

protected:
	//角色
	UPROPERTY(BlueprintReadOnly, Category = "YCN|Animation")
	TObjectPtr<AYCNCharacterBase>YCNCharacter;

	//角色移动组件
	UPROPERTY(BlueprintReadOnly, Category = "YCN|Animation")
	TObjectPtr<UCharacterMovementComponent>CharacterMovement;

	//速度
	UPROPERTY(BlueprintReadOnly, Category = "YCN|Animation")
	float Speed;

	//是否在移动
	UPROPERTY(BlueprintReadOnly, Category = "YCN|Animation")
	bool bShouldMove;
};
