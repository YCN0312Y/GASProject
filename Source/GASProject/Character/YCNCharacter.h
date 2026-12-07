// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GASProject/Character/YCNCharacterBase.h"
#include "YCNCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

UCLASS()
class GASPROJECT_API AYCNCharacter : public AYCNCharacterBase
{
	GENERATED_BODY()

public:
	AYCNCharacter();
	
	virtual void PossessedBy(AController* NewController) override;

	virtual void OnRep_PlayerState() override;

private:
	virtual void InitAbilityActorInfo()override;

private:
	//弹簧臂
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent>SpringArm;

	//摄像机
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN|Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent>Camera;

public:
	/* Begin IYCNCombat Interface */

	//获取等级
	virtual int32 GetActorLevel()override;

	/* End IYCNCombat Interface */
};
