// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GASProject/Character/YCNCharacterBase.h"
#include "GASProject/Interface/YCNEnemyInterface.h"
#include "YCNEnemy.generated.h"

UCLASS()
class GASPROJECT_API AYCNEnemy : public AYCNCharacterBase, public IYCNEnemyInterface
{
	GENERATED_BODY()

public:
	AYCNEnemy();

protected:
	virtual void BeginPlay() override;

	virtual void InitAbilityActorInfo()override;

public:
	/* Begin IYCNEnemy Interface */

	//高亮Actor
	virtual void HighLightActor()override;
	//取消高亮
	virtual void UnHighLightActor()override;

	/* End IYCNEnemy Interface */

	/* Begin IYCNCombat Interface */

	//获取等级
	virtual int32 GetActorLevel()override;

	/* End IYCNCombat Interface */
private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "YCN|Player", meta = (AllowPrivateAccess = "true"))
	int32 Level = 1;

};
