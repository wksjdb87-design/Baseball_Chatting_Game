#include "BCGPlayerController.h"
#include "UI/BCGChatInput.h"
#include "Kismet/KismetSystemLibrary.h"

void ABCGPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	// 게임 모드를  UI에서만 사용가능하게 설정함
	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);
	
	if (IsValid(ChatInputWidgetClass) == true)
	{
		ChatInputWidgetInstance = CreateWidget<UBCGChatInput>(this, ChatInputWidgetClass);
		if (IsValid(ChatInputWidgetInstance) == true)
		{
			ChatInputWidgetInstance->AddToViewport();
		}
	}
}

void ABCGPlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	ChatMessageString = InChatMessageString;
	
	PrintChatMessageString(ChatMessageString);
}

void ABCGPlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	UKismetSystemLibrary::PrintString(this, ChatMessageString, true, true, FLinearColor::Red, 5.0f);
}