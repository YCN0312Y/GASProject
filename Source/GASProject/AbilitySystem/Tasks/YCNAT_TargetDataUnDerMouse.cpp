// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "AbilitySystem/Tasks/YCNAT_TargetDataUnDerMouse.h"
#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbility.h"
#include "GameFramework/PlayerController.h"

void UYCNAT_TargetDataUnDerMouse::Activate()
{
	if (Ability->GetCurrentActorInfo()->PlayerController->IsLocalController())
	{
		//客户端玩家就发送鼠标数据
		SendMouseCursorData();
	}
	else
	{
		const FGameplayAbilitySpecHandle SpecHandle = GetAbilitySpecHandle();
		const FPredictionKey ActivationPredictionKey = GetActivationPredictionKey();
		//客户端数据到达服务器就广播
		AbilitySystemComponent.Get()->AbilityTargetDataSetDelegate(
			SpecHandle, ActivationPredictionKey).AddUObject(this,&UYCNAT_TargetDataUnDerMouse::HandleAbilityTargetDataSetDelegate);
		
		if (!AbilitySystemComponent.Get()->CallReplicatedTargetDataDelegatesIfSet(SpecHandle, ActivationPredictionKey))
		{
			//当前这次激活的技能没有到达服务器就等待远程客户端数据
			SetWaitingOnRemotePlayerData();
		}
	}
}

void UYCNAT_TargetDataUnDerMouse::SendMouseCursorData()
{
	if (!AbilitySystemComponent.IsValid() || !Ability) return;

	const FGameplayAbilityActorInfo* ActorInfo = Ability->GetCurrentActorInfo();
	APlayerController* PC = ActorInfo ? ActorInfo->PlayerController.Get() : nullptr;
	if (!PC) return;

	//创建预测键
	FScopedPredictionWindow ScopedPrediction(AbilitySystemComponent.Get());

	FHitResult CursorHit;
	//获取光标下方的命中结果
	PC->GetHitResultUnderCursor(ECC_Visibility, false, CursorHit);

	//用来统一管理和传递目标数据的容器
	FGameplayAbilityTargetDataHandle DataHandle;
	//单次命中结果的目标数据结构体
	FGameplayAbilityTargetData_SingleTargetHit* Data = new FGameplayAbilityTargetData_SingleTargetHit();
	Data->HitResult = CursorHit;
	DataHandle.Add(Data);

	//服务器设置复制目标数据，发送RPC
	AbilitySystemComponent->ServerSetReplicatedTargetData(
		GetAbilitySpecHandle(),
		GetActivationPredictionKey(),
		DataHandle,
		FGameplayTag(), 
		AbilitySystemComponent->ScopedPredictionKey);

	if (ShouldBroadcastAbilityTaskDelegates())
	{
		//当前技能处于激活状态就播放广播
		ValueData.Broadcast(DataHandle);
	}
}

void UYCNAT_TargetDataUnDerMouse::HandleAbilityTargetDataSetDelegate(const FGameplayAbilityTargetDataHandle& DataHandle, FGameplayTag ActivationTag)
{
	FGameplayAbilityTargetDataHandle LocalDataHandle = DataHandle;

	//消费客户端发送过来的目标数据
	if (!AbilitySystemComponent.IsValid()) return;
	
	//清理客户端同步过来的目标数据
	AbilitySystemComponent->ConsumeClientReplicatedTargetData(GetAbilitySpecHandle(), GetActivationPredictionKey());

	//通知技能蓝图
	if (ShouldBroadcastAbilityTaskDelegates())
	{
		ValueData.Broadcast(LocalDataHandle);
	}
	
}

UYCNAT_TargetDataUnDerMouse* UYCNAT_TargetDataUnDerMouse::CreateTargetDataUnderMouse(UGameplayAbility* OwningAbility)
{
	UYCNAT_TargetDataUnDerMouse* NewObj = NewAbilityTask<UYCNAT_TargetDataUnDerMouse>(OwningAbility);

	return NewObj;
}
