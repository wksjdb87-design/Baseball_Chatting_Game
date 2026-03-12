#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BCGPawn.generated.h"

UCLASS()
class BASEBALL_CHAT_GAME_API ABCGPawn : public APawn
{
	GENERATED_BODY()
	
protected:
	virtual void BeginPlay() override;
	
	virtual void PossessedBy(AController* NewController) override;
};
