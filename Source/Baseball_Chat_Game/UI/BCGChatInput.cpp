#include "BCGChatInput.h"
#include "Components/EditableTextBox.h"
#include "Player/BCGPlayerController.h"
#include "Serialization/ShaderKeyGenerator.h"

void UBCGChatInput::NativeConstruct()
{
	Super::NativeConstruct();
	
	// OnTextCommitted라는 이벤트에 델리게이트를 이용해 연결이 되어 있지 않다면 연결을 해준다
	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == false)
	{
		EditableTextBox_ChatInput->OnTextCommitted.AddDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
}

void UBCGChatInput::NativeDestruct()
{
	Super::NativeDestruct();
	
	// OnTextCommitted라는 이벤트에 델리게이트를 이용해 연결이 되어 있다면 연결을 끊어준다
	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == true)
	{
		EditableTextBox_ChatInput->OnTextCommitted.RemoveDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
}

void UBCGChatInput::OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	// 어떠한 동작을 하여 텍스트가 제출이 된다면
	if (CommitMethod == ETextCommit::OnEnter)
	{
		// GetOwningPlayer() 함수는 플레이어 컨트롤러를 가지고 온다
		APlayerController* OwningPlayerController = GetOwningPlayer();
		if (IsValid(OwningPlayerController) == true)
		{
			ABCGPlayerController* OwningBCGPlayerController = Cast<ABCGPlayerController>(OwningPlayerController);
			if (IsValid(OwningBCGPlayerController) == true)
			{
				OwningBCGPlayerController->SetChatMessageString(Text.ToString());
				
				EditableTextBox_ChatInput->SetText(FText());
			}
		}
	}
}
