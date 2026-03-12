#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BCGPlayerController.generated.h"

class UBCGChatInput;
class UUserWidget;

UCLASS()
class BASEBALL_CHAT_GAME_API ABCGPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	ABCGPlayerController();
	
	virtual  void BeginPlay() override;
	
	void SetChatMessageString(const FString& InChatMessageString);
	
	void PrintChatMessageString(const FString& InChatMessageString);
	
	UFUNCTION(Client, Reliable)
	void ClientRPCPrintChatMessageString(const FString& InChatMessageString);
	
	UFUNCTION(Server, Reliable)
	void ServerRPCPrintChatMessageString(const FString& InChatMessageString);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UBCGChatInput> ChatInputWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UBCGChatInput> ChatInputWidgetInstance;
	
	FString ChatMessageString;
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> NotificationTextWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UUserWidget> NotificationTextWidgetInstance;
	
public:
	UPROPERTY(Replicated, BlueprintReadOnly)
	FText NotificationText;
};