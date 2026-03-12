#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BCGGameModeBase.generated.h"

class ABCGPlayerController;

UCLASS()
class BASEBALL_CHAT_GAME_API ABCGGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay() override;
	
	virtual void OnPostLogin(AController* NewPlayer) override;
	
	FString GenerateSecretNumber();
	
	bool IsGuessNumberString(const FString& InNumberString);
	
	FString JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString);
	
	void PrintChatMessageString(ABCGPlayerController* InChattingPlayerController, const FString& InChatMessageString);
	
	void IncreaseGuessCount(ABCGPlayerController* InChattingPlayerController);
	
	void ResetGame();
	
	void JudgeGame(ABCGPlayerController* InChattingPlayerController, int InStrikeCount);
	
protected:
	FString SecretNumberString;
	
	TArray<TObjectPtr<ABCGPlayerController>> AllPlayerControllers;
};
