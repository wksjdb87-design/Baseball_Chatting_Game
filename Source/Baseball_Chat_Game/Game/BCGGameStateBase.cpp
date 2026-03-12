#include "Game/BCGGameStateBase.h"
#include "Kismet/GameplayStatics.h"
#include "Player/BCGPlayerController.h"

// 플레이어가 서버에 접속했을 때 로그인 메시지를 모든 클라이언트에 출력하는 함수이다
void ABCGGameStateBase::MulticastRPCBroadcastLoginMessage_Implementation(const FString& InNameString)
{
	// 서버가 아니고 클라이언트라면
	if (HasAuthority() == false)
	{
		// 내 컴퓨터에는 나 자신의 컨트롤러밖에 없기에 World의 0번째 컨트롤러를 불러오면 로컬컨트롤러가 된다
		APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (IsValid(PlayerController) == true)
		{
			ABCGPlayerController* BcgPlayerController = Cast<ABCGPlayerController>(PlayerController);
			if (IsValid(BcgPlayerController) == true)
			{
				FString NotificationString = InNameString + TEXT(" has joined the game.");
				BcgPlayerController->PrintChatMessageString(NotificationString);
			}
		}
	}
}