#include "CoopPuzzleGameMode.h"
#include "CoopPuzzleGameState.h"
#include "Gameplay/CoopPuzzleCharacter.h"

ACoopPuzzleGameMode::ACoopPuzzleGameMode()
{
    DefaultPawnClass = ACoopPuzzleCharacter::StaticClass();
    GameStateClass = ACoopPuzzleGameState::StaticClass();
}

void ACoopPuzzleGameMode::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);

    if (ACoopPuzzleGameState* CoopGameState = GetGameState<ACoopPuzzleGameState>())
    {
        CoopGameState->SetConnectedPlayerCount(GameState.Get()->PlayerArray.Num());
    }
}
