#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "BCGChatInput.generated.h"

class UEditableTextBox;

UCLASS()
class BASEBALL_CHAT_GAME_API UBCGChatInput : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
protected:
	UFUNCTION()
	void OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod);
	
public:
	// 에디터의 블루프린트 위젯을 C++ 변수에 자동으로 연결해준다, 다만 변수 이름은 위젯 이름과 같아야 한다
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UEditableTextBox> EditableTextBox_ChatInput;
};
