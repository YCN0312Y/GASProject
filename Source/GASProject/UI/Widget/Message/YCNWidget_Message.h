// Copyright © 2026 YuChangNian. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GASProject/UI/Widget/YCNWidget_ActivatableWidgetBase.h"
#include "YCNWidget_Message.generated.h"

class UCommonLazyImage;
class UCommonTextBlock;

UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class GASPROJECT_API UYCNWidget_Message : public UYCNWidget_ActivatableWidgetBase
{
	GENERATED_BODY()
	
public:
	//图标
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UCommonLazyImage>CommonImage_Icon;
	//消息
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UCommonTextBlock>CommonText_Message;

public:
	UFUNCTION(BlueprintCallable, Category = "YCN|Message Widget")
	void InitMessageData(TSoftObjectPtr<UTexture2D> InImage, const FText& InMessage);
};
