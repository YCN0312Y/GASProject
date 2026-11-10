// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "YCNCharacterBase.generated.h"

class USkeletalMeshComponent;

UCLASS(Abstract)
class GASPROJECT_API AYCNCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	AYCNCharacterBase();

protected:
	virtual void BeginPlay() override;

protected:
	//武器
	UPROPERTY(EditAnywhere, Category = "YCN|Weapon")
	TObjectPtr<USkeletalMeshComponent>Weapon;

};
