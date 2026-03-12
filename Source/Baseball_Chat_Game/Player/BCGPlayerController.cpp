#include "BCGPlayerController.h"

#include "Baseball_Chat_Game.h"
#include "BCGPlayerState.h"
#include "EngineUtils.h"
#include "UI/BCGChatInput.h"
#include "Game/BCGGameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Net/UnrealNetwork.h"

ABCGPlayerController::ABCGPlayerController()
{
	bReplicates = true;
}

void ABCGPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	// 로컬 컨트롤러가 아니라면
	if (IsLocalController() == false)
	{
		return;
	}
	
	// 플레이어의 입력을 UI 위젯에서만 받도록 설정한다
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
	
	if (IsValid(NotificationTextWidgetClass) == true)
	{
		NotificationTextWidgetInstance = CreateWidget<UUserWidget>(this, NotificationTextWidgetClass);
		if (IsValid(NotificationTextWidgetInstance) == true)
		{
			NotificationTextWidgetInstance->AddToViewport();
		}
	}
}

// 입력 받은 텍스트를 서버로 전달해주는 함수이다
void ABCGPlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	ChatMessageString = InChatMessageString;
	
	if (IsLocalController() == true)
	{
		ABCGPlayerState* BCGPlayerState = GetPlayerState<ABCGPlayerState>();
		if (IsValid(BCGPlayerState) == true)
		{
			ServerRPCPrintChatMessageString(InChatMessageString);
		}
	}
}

// 플레이어들의 화면에 텍스트를 출력해주는 함수이다
void ABCGPlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	// 실행중인 액터가 어떤 NetMode에서 실행되는지 확인하기 위한 디버그 로그이다
	// FString NetModeString = BCGFunctionLibrary::GetNetModeString(this);
	// FString CombinedMessageString = FString::Printf(TEXT("%s : %s"), *NetModeString, *InChatMessageString);
	// BCGFunctionLibrary::MyPrintString(this, CombinedMessageString, 10.f);
	
	BCGFunctionLibrary::MyPrintString(this, InChatMessageString, 10.f);
}

// NotificationText를 복제 할 대상으로 등록하겠다는 함수이다
void ABCGPlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ThisClass, NotificationText);
}

// RPC를 만들 때는 _Implementation를 함수 이름 뒤에 붙여줘야 한다
// 서버에서 호출되며 해당 클라이언트에서 실행되는 RPC 함수이다
void ABCGPlayerController::ClientRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	PrintChatMessageString(InChatMessageString);
}

// 서버에서 호출되며 각 클라이언트에서 실행되는 RPC 함수이다
void ABCGPlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	AGameModeBase* GameModeBase = UGameplayStatics::GetGameMode(this);
	if (IsValid(GameModeBase) == true)
	{
		ABCGGameModeBase* BCGGameModeBase = Cast<ABCGGameModeBase>(GameModeBase);
		if (IsValid(BCGGameModeBase) == true)
		{
			BCGGameModeBase->PrintChatMessageString(this, InChatMessageString);
		}
	}
}