#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "CoopPuzzleGameMode.generated.h"

UCLASS()
class COOPPUZZLE_API ACoopPuzzleGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ACoopPuzzleGameMode();

protected:
    virtual void PostLogin(APlayerController* NewPlayer) override;
};
