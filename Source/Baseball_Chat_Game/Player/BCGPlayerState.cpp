#include "Player/BCGPlayerState.h"
#include "Net/UnrealNetwork.h"

ABCGPlayerState::ABCGPlayerState()
	: PlayerNameString(TEXT("None")),
      CurrentGuessCount(0),
      MaxGuessCount(3)
{
	 bReplicates = true;
}

// PlayerNameString와 CurrentGuessCount를 복제 할 대상으로 등록하겠다는 함수이다
void ABCGPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ThisClass, PlayerNameString);
	DOREPLIFETIME(ThisClass, CurrentGuessCount);
}

FString ABCGPlayerState::GetPlayerInfoString()
{
	FString PlayerInfoString = PlayerNameString + TEXT("(") + FString::FromInt(CurrentGuessCount) + TEXT(" / ") + FString::FromInt(MaxGuessCount) + TEXT(")");
	return PlayerInfoString;
}