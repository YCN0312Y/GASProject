// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "YCNPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class IYCNEnemyInterface;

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

	//移动
	UPROPERTY(EditDefaultsOnly, Category = "YCN")
	TObjectPtr<UInputAction>MoveAction;
	
	//上一个目标
	TScriptInterface<IYCNEnemyInterface> LastActor;
	TScriptInterface<IYCNEnemyInterface> ThisActor;
private:
	//移动
	void Move(const FInputActionValue& InValue);

	//光标追踪
	void CursorTrack();
};
