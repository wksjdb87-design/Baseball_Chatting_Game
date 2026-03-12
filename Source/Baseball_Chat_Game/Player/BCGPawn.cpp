#include "BCGPawn.h"
#include "Baseball_Chat_Game.h"

void ABCGPawn::BeginPlay()
{
	Super::BeginPlay();
	
	FString NetRoleString = BCGFunctionLibrary::GetRoleString(this);
	FString CombinedString = FString::Printf(TEXT("CXPawn::BeginPlay() %s [%s]"), *BCGFunctionLibrary::GetNetModeString(this), *NetRoleString);
	BCGFunctionLibrary::MyPrintString(this, CombinedString, 10.f);
}

void ABCGPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	FString NetRoleString = BCGFunctionLibrary::GetRoleString(this);
	FString CombinedString = FString::Printf(TEXT("CXPawn::PossessedBy() %s [%s]"), *BCGFunctionLibrary::GetNetModeString(this), *NetRoleString);
	BCGFunctionLibrary::MyPrintString(this, CombinedString, 10.f);
}