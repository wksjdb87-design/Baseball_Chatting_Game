#pragma once

#include "CoreMinimal.h"

class BCGFunctionLibrary
{
public:
	// BCGFunctionLibrary클래스의 객체를 생성하지 않아도 함수를 호출할 수 있도록 static 함수로 선언한다
	static void MyPrintString(const AActor* InWorldContextActor, const FString& InString, float InTimeToDisplay = 1.0f, FColor InColor = FColor::Cyan)
	{
		// 화면에 메시지를 출력하기 위해 GEngine이 유효한지
		// NetMode를 확인할 수 있는 Actor가 유효한지 확인한다
		if (IsValid(GEngine) == true && IsValid(InWorldContextActor) == true)
		{
			// InWorldContextActor의 NetMode가 Client 또는 ListenServer인 경우 실행한다
			if (InWorldContextActor->GetNetMode() == NM_Client || InWorldContextActor->GetNetMode() == NM_ListenServer)
			{
				GEngine->AddOnScreenDebugMessage(-1, InTimeToDisplay, InColor, InString);
			}
			// NetMode가 Client, ListenServer 가 아니라면 로그를 출력한다
			else
			{
				UE_LOG(LogTemp, Log, TEXT("%s"), *InString);
			}
		}
	}
	
	// InWorldContextActor의 NetMode를 확인 후 문자열로 반환한다
	static FString GetNetModeString(const AActor* InWorldContextActor)
	{
		FString NetModeString = TEXT("None");
		
		if (IsValid(InWorldContextActor) == true)
		{
			ENetMode NetMode = InWorldContextActor->GetNetMode();
			if (NetMode == NM_Client)
			{
				NetModeString = TEXT("Client");
			}
			else
			{
				if (NetMode == NM_Standalone)
				{
					NetModeString = TEXT("Standalone");
				}
				else
				{
					NetModeString = TEXT("Server");
				}
			}	
		}
		
		return NetModeString;
	}
	
	// 현재 실행 환경을 기준으로 Actor의 LocalRole과 RemoteRole을 문자열로 반환한다
	static FString GetRoleString(const AActor* InActor)
	{
		FString RoleString = TEXT("None");
		
		if (IsValid(InActor) == true)
		{
			FString LocalRoleString = UEnum::GetValueAsString(TEXT("Engine.ENetRole"), InActor->GetLocalRole());
			FString RemoteRoleString = UEnum::GetValueAsString(TEXT("Engine.ENetRole"), InActor->GetRemoteRole());
			
			RoleString = FString::Printf(TEXT("%s / %s"), *LocalRoleString, *RemoteRoleString);
		}
		
		return RoleString;
	}
};
