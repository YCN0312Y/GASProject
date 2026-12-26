// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GameplayTagContainer.h"
#include "YCNPlayerController.generated.h"

class UInputMappingContext;
class IYCNEnemyInterface;
class UYCNInputConfigDataAsset;
class UYCNAbilitySystemComponent;
class USplineComponent;
class ACharacter;
class UYCNWidget_DamageComponent;

struct FGameplayTag;
struct FInputActionValue;

UCLASS()
class GASPROJECT_API AYCNPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AYCNPlayerController();

protected:
	virtual void BeginPlay()override;

	//设置输入组件
	virtual void SetupInputComponent()override;

	virtual void PlayerTick(float DeltaTime)override;

private:
	//上下文
	UPROPERTY(EditDefaultsOnly, Category = "YCN")
	TObjectPtr<UInputMappingContext>YCNContext;

	//光标命中
	FHitResult CursorHit;
	//上一个目标
	TScriptInterface<IYCNEnemyInterface> LastActor;
	TScriptInterface<IYCNEnemyInterface> ThisActor;

	//输入配置
	UPROPERTY(EditDefaultsOnly, Category = "YCN")
	TObjectPtr<UYCNInputConfigDataAsset>InputConfig;

	UPROPERTY(Transient)
	TObjectPtr<UYCNAbilitySystemComponent>YCNAbilitySystemComponent;

	//样条线
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USplineComponent>Spline;
	//缓存目标位置
	FVector CachedDestination = FVector::ZeroVector;
	//鼠标跟随时间
	float FollowTime = 0.f;
	//短按值
	float ShortPressThreshpld = 0.5f;
	//自动跑
	bool bAutoRunning = false;
	//是否选中了目标
	bool bTargeting = false;

	UPROPERTY(EditDefaultsOnly, Category = "YCN")
	float AutoRunAcceptanceRedius = 50.f;

	// 伤害飘字组件类
	UPROPERTY(EditDefaultsOnly, Category = "YCN|Damage")
	TSubclassOf<UYCNWidget_DamageComponent> DamageComponentClass;
private:
	/* 绑定回调 */
	//移动
	void Move();
	//按下
	void AbilityInputTagPressed(FGameplayTag InInputTag);
	//释放
	void AbilityInputTagReleased(FGameplayTag InInputTag);
	//持续按住
	void AbilityInputTagHeld(FGameplayTag InInputTag);

	//光标追踪
	void CursorTrack();

public:
	//显示伤害
	UFUNCTION(Client, Reliable)
	void ShowDamageNumber(float InDamageValue, ACharacter* InTargetActor, bool bBlockedHit, bool bCriticalHit);

	UYCNAbilitySystemComponent* GetYCNASC();
};