#include "BCGGameModeBase.h"
#include "BCGGameStateBase.h"
#include "Player/BCGPlayerController.h"
#include "EngineUtils.h"
#include "Player/BCGPlayerState.h"

void ABCGGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	
	SecretNumberString = GenerateSecretNumber();
	UE_LOG(LogTemp, Error, TEXT("%s"), *SecretNumberString);
}

// 새로운 플레이어가 서버에 접속했을 때 로그인 메시지를 출력하고, 해당 플레이어 컨트롤러를 리스트에 저장하는 함수이다
void ABCGGameModeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);
	
	ABCGPlayerController* BCGPlayerController = Cast<ABCGPlayerController>(NewPlayer);
	if (IsValid(BCGPlayerController) == true)
	{
		BCGPlayerController->NotificationText = FText::FromString(TEXT("Connected to the game server"));
		
		AllPlayerControllers.Add(BCGPlayerController);
		
		ABCGPlayerState* BCGPlayerState =  BCGPlayerController->GetPlayerState<ABCGPlayerState>();
		if (IsValid(BCGPlayerState) == true)
		{
			BCGPlayerState->PlayerNameString = TEXT("Player") + FString::FromInt(AllPlayerControllers.Num());
		}
		
		ABCGGameStateBase* BCGGameStateBase = GetGameState<ABCGGameStateBase>();
		if (IsValid(BCGGameStateBase) == true)
		{
			BCGGameStateBase->MulticastRPCBroadcastLoginMessage(BCGPlayerState->PlayerNameString);
		}
	}
}

// 중복되지 않는 랜덤한 3개의 숫자를 만들어 주는 함수이다
FString ABCGGameModeBase::GenerateSecretNumber()
{
	// Numbers 배열을 생성 후 1부터 9까지 추가한다
	TArray<int32> Numbers;
	for (int32 i = 1; i <= 9; ++i)
	{
		Numbers.Add(i);
	}
	
	// 현재 시간을 이용해 랜덤 값이 매번 다르게 나오도록 초기화한다
	FMath::RandInit(FDateTime::Now().GetTicks());
	// FilterByPredicate() 함수는 조건에 맞는 값만 배열에 남긴다
	Numbers = Numbers.FilterByPredicate([](int32 Num) { return Num > 0; });
	
	FString Result;
	for (int32 i = 0; i < 3; ++i)
	{
		int32 Index = FMath::RandRange(0, Numbers.Num() - 1);
		Result.Append(FString::FromInt(Numbers[Index]));
		Numbers.RemoveAt(Index);
	}
	
	return Result;
}

// 입력한 문자열이 게임 진행에 유효한 3자리 숫자인지 확인하는 함수이다
bool ABCGGameModeBase::IsGuessNumberString(const FString& InNumberString)
{
	bool bCanPlay = false;
	
	do
	{
		// 입력한 값의 자리수가 3자리가 아니면 break 한다
		if (InNumberString.Len() != 3)
		{
			break;
		}
		
		bool bIsUnique = true;
		// TSet은 중복을 허용하지 않고 중복되는 값은 한 번만 저장한다
		TSet<TCHAR> UniqueDigits;
		for (TCHAR C : InNumberString)
		{
			// 입력한 값에 문자가 포함되어 있거나 0이 있으면 break 한다
			if (FChar::IsDigit(C) == false || C == '0')
			{
				bIsUnique = false;
				break;
			}
			
			UniqueDigits.Add(C);
		}
		
		if (bIsUnique == false)
		{
			break;
		}
		
		if (UniqueDigits.Num() != 3)
		{
			break;
		}
		
		bCanPlay = true;
		
	} while (false);
	
	return bCanPlay;
}

// 입력 받은 3자리 수를 정답 숫자와 비교해 Strike와 Ball 결과를 출력해주는 함수이다
FString ABCGGameModeBase::JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString)
{
	int StrikeCount = 0, BallCount = 0;
	
	for (int32 i = 0; i < 3; ++i)
	{
		// 입력한 3자리 수를 랜덤한 3자리 수와 비교해서 숫자와 자리가 둘 다 맞다면 StrikeCount가 증가한다
		if (InSecretNumberString[i] == InGuessNumberString[i])
		{
			StrikeCount++;
		}
		// 위의 조건이 아니지만 입력한 3자리 수가 랜덤한 3자리 수에 포함이 되어 있다면 BallCount가 증가한다
		else
		{
			FString PlayerGuessChar = FString::Printf(TEXT("%c"), InGuessNumberString[i]);
			if (InSecretNumberString.Contains(PlayerGuessChar))
			{
				BallCount++;
			}
		}
	}
	
	// 입력한 3자리 수가 랜덤한 3자리 수와 겹치는 게 하나도 없다면 OUT 텍스트를 출력한다
	if (StrikeCount == 0 && BallCount == 0)
	{
		return TEXT("OUT");
	}
	
	return FString::Printf(TEXT("%dS %dB"), StrikeCount, BallCount);
}

// 채팅 메시지가 게임을 위한 메시지면 결과를 계산해 출력하고, 아니라면 메시지만 출력해주는 함수이다
void ABCGGameModeBase::PrintChatMessageString(ABCGPlayerController* InChattingPlayerController,
	const FString& InChatMessageString)
{
	FString ChatMessageString = InChatMessageString;
	// int Index = InChatMessageString.Len() - 3;
	// FString GuessNumberString = InChatMessageString.RightChop(Index);
	if (IsGuessNumberString(ChatMessageString) == true)
	{
		FString JudgeResultString = JudgeResult(SecretNumberString, ChatMessageString);
		
		IncreaseGuessCount(InChattingPlayerController);
		
		for (TActorIterator<ABCGPlayerController> It(GetWorld()); It; ++It)
		{
			ABCGPlayerController* BCGPlayerController = *It;
			if (IsValid(BCGPlayerController) == true)
			{
				ABCGPlayerState* PlayerState = InChattingPlayerController->GetPlayerState<ABCGPlayerState>();
				UE_LOG(LogTemp, Warning, TEXT("%d"), PlayerState->CurrentGuessCount);
				if (IsValid(PlayerState) == true)
				{
					FString CombineMessageString = PlayerState->GetPlayerInfoString() + InChatMessageString + TEXT(" -> ") + JudgeResultString;
					BCGPlayerController->ClientRPCPrintChatMessageString(CombineMessageString);
				}
			}
		}
		int32 StrikeCount = FCString::Atoi(*JudgeResultString.Left(1));
		JudgeGame(InChattingPlayerController, StrikeCount);
	}
	else
	{
		// TActorIterator는 월드에 존재하는 특정 타입의 액터들을 하나씩 찾아서 사용할 수 있게 해주는 반복자이다
		// 서버에는 접속 중인 클라이언트 수만큼 PlayerController가 존재하는데 그 모든 컨트롤러를 찾아 메시지를 띄워준다
		for (TActorIterator<ABCGPlayerController> It(GetWorld()); It; ++It)
		{
			ABCGPlayerController* BCGPlayerController = *It;
			if (IsValid(BCGPlayerController) == true)
			{
				ABCGPlayerState* PlayerState = InChattingPlayerController->GetPlayerState<ABCGPlayerState>();
				if (IsValid(PlayerState) == true)
				{
					// FString CombineMessageString = PlayerState->GetPlayerInfoString()+ InChatMessageString;
					BCGPlayerController->ClientRPCPrintChatMessageString(TEXT("중복되지 않는 3자리 숫자만을 입력해주세요"));
				}
			}
		}
	}
}

// 질문 카운트를 증가시켜주는 함수이다
void ABCGGameModeBase::IncreaseGuessCount(ABCGPlayerController* InChattingPlayerController)
{
	ABCGPlayerState* BCGPlayerState = InChattingPlayerController->GetPlayerState<ABCGPlayerState>();
	if (IsValid(BCGPlayerState) == true)
	{
		BCGPlayerState->CurrentGuessCount++;
	}
}

// 게임이 끝났을 때 초기화 하는 함수이다
void ABCGGameModeBase::ResetGame()
{
	SecretNumberString = GenerateSecretNumber();
	UE_LOG(LogTemp, Error, TEXT("%s"), *SecretNumberString);
	
	for (const auto& BCGPlayerController : AllPlayerControllers)
	{
		ABCGPlayerState* BCGPlayerState = BCGPlayerController->GetPlayerState<ABCGPlayerState>();
		if (IsValid(BCGPlayerState) == true)
		{
			BCGPlayerState->CurrentGuessCount = 0;
		}
	}
}

// 
void ABCGGameModeBase::JudgeGame(ABCGPlayerController* InChattingPlayerController, int InStrikeCount)
{
	// 게임 플레이 중 StrikeCount 3이 되면 NotificationText를 설정해주고 게임을 초기화 한다
	if (InStrikeCount == 3)
	{
		ABCGPlayerState* BCGPlayerState = InChattingPlayerController->GetPlayerState<ABCGPlayerState>();
		for (const auto& BCGPlayerController : AllPlayerControllers)
		{
			if (IsValid(BCGPlayerState) == true)
			{
				FString CombineMessageString = BCGPlayerState->PlayerNameString + TEXT(" has won the game.");
				BCGPlayerController->NotificationText = FText::FromString(CombineMessageString);
			}
		}
		
		ResetGame();
	}
	// 
	else
	{
		bool bIsDraw = true;
		for (const auto& BCGPlayerController : AllPlayerControllers)
		{
			ABCGPlayerState* BCGPlayerState = InChattingPlayerController->GetPlayerState<ABCGPlayerState>();
			if (IsValid(BCGPlayerState) == true)
			{
				if (BCGPlayerState->CurrentGuessCount < BCGPlayerState->MaxGuessCount)
				{
					bIsDraw = false;
					break;
				}
			}
		}
		
		if (bIsDraw == true)
		{
			for (const auto& BCGPlayerController : AllPlayerControllers)
			{
				BCGPlayerController->NotificationText = FText::FromString(TEXT("Draw..."));
			}
			
			ResetGame();
		}
	}
}