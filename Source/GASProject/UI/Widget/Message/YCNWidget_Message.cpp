// Copyright © 2026 YuChangNian. All Rights Reserved.

#include "GASProject/UI/Widget/Message/YCNWidget_Message.h"
#include "CommonLazyImage.h"
#include "CommonTextBlock.h"

void UYCNWidget_Message::InitMessageData(TSoftObjectPtr<UTexture2D> InImage, const FText& InMessage)
{
	if (InImage.IsNull() || !IsValid(CommonImage_Icon) || !IsValid(CommonText_Message))return;

	CommonText_Message->SetText(InMessage);
	CommonImage_Icon->SetBrushFromLazyTexture(InImage);
}
