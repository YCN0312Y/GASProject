// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Character/YCNCharacterBase.h"
#include "Interface/YCNEnemyInterface.h"
#include "UI/WidgetData/YCNWidgetData_HUD.h"
#include "AbilitySystem/DataAsset/YCNCharacterClassInfoDataAsset.h"
#include "YCNEnemy.generated.h"

class UWidgetComponent;
UCLASS()
class GASPROJECT_API AYCNEnemy : public AYCNCharacterBase, public IYCNEnemyInterface
{
	GENERATED_BODY()

public:
	AYCNEnemy();

protected:
	virtual void BeginPlay() override;

	virtual void InitAbilityActorInfo()override;

	//初始化默认属性集
	virtual void InitializeDefaultAttributes()const override;

public:
	/* Begin IYCNEnemy Interface */
	//高亮Actor
	virtual void HighLightActor()override;
	//取消高亮
	virtual void UnHighLightActor()override;

	/* Begin IYCNCombat Interface */
	//获取等级
	virtual int32 GetActorLevel()override;
private:
	//敌人等级
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "YCN", meta = (AllowPrivateAccess = "true"))
	int32 Level = 1;

protected:
	//生命条
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UWidgetComponent> HealthBar;

	//角色职业
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "YCN")
	ECharacterClass CharacterClass = ECharacterClass::Warrior;

public:
	//生命值
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangedDelegate OnHealthChanged;
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangedDelegate OnMaxHealthChanged;
};
