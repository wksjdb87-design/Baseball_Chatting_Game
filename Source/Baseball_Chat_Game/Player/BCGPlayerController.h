#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BCGPlayerController.generated.h"

class UBCGChatInput;

UCLASS()
class BASEBALL_CHAT_GAME_API ABCGPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	virtual  void BeginPlay() override;
	
	void SetChatMessageString(const FString& InChatMessageString);
	
	void PrintChatMessageString(const FString& InChatMessageString);
	
protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UBCGChatInput> ChatInputWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UBCGChatInput> ChatInputWidgetInstance;
	
	FString ChatMessageString;
};
