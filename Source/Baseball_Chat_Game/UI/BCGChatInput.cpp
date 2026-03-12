#include "BCGChatInput.h"
#include "Components/EditableTextBox.h"
#include "Player/BCGPlayerController.h"
//#include "Serialization/ShaderKeyGenerator.h"

// 바인딩 되어 있지 않은 함수를 이벤트에 연결해주는 함수이다
void UBCGChatInput::NativeConstruct()
{
	Super::NativeConstruct();
	
	// OnTextCommitted 이벤트에 OnChatInputTextCommitted 함수가 바인딩되어 있는지 확인한다
	// 바인딩되어 있지 않다면 델리게이트를 이용해 이벤트와 연결한다
	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == false)
	{
		EditableTextBox_ChatInput->OnTextCommitted.AddDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
}

// 이벤트에 바인딩된 함수의 연결을 끊어주는 함수이다
void UBCGChatInput::NativeDestruct()
{
	Super::NativeDestruct();
	
	// OnTextCommitted 이벤트에 OnChatInputTextCommitted 함수가 바인딩되어 있는지 확인한다
	// 바인딩되어 있다면 이벤트와의 연결을 끊어준다
	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == true)
	{
		EditableTextBox_ChatInput->OnTextCommitted.RemoveDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
}

// 플레이어가 입력한 메시지를 PlayerController에 전달하고 입력 박스를 초기화 하는 함수이다
void UBCGChatInput::OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	// 엔터 키로 텍스트가 제출된 경우
	if (CommitMethod == ETextCommit::OnEnter)
	{
		// GetOwningPlayer()는 위젯을 소유하고 있는 PlayerController를 가져온다
		APlayerController* OwningPlayerController = GetOwningPlayer();
		if (IsValid(OwningPlayerController) == true)
		{
			ABCGPlayerController* OwningBCGPlayerController = Cast<ABCGPlayerController>(OwningPlayerController);
			if (IsValid(OwningBCGPlayerController) == true)
			{
			    // PlayerController에 구현 된 SetChatMessageString() 함수를 호출하여 채팅 메시지를 전달해준다
				OwningBCGPlayerController->SetChatMessageString(Text.ToString());
				
				// 채팅 메시지를 전달 후 입력 박스를 초기화 해준다
				EditableTextBox_ChatInput->SetText(FText());
			}
		}
	}
}
