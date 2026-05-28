#include "CoopPuzzleGameState.h"
#include "Net/UnrealNetwork.h"

ACoopPuzzleGameState::ACoopPuzzleGameState()
{
    bReplicates = true;
}

void ACoopPuzzleGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ACoopPuzzleGameState, ConnectedPlayerCount);
    DOREPLIFETIME(ACoopPuzzleGameState, SolvedRoomCount);
}

void ACoopPuzzleGameState::SetConnectedPlayerCount(int32 NewCount)
{
    if (HasAuthority())
    {
        ConnectedPlayerCount = NewCount;
        OnRep_ConnectedPlayerCount();
    }
}

void ACoopPuzzleGameState::SetSolvedRoomCount(int32 NewCount)
{
    if (HasAuthority())
    {
        SolvedRoomCount = NewCount;
        OnRep_SolvedRoomCount();
    }
}

void ACoopPuzzleGameState::OnRep_ConnectedPlayerCount()
{
}

void ACoopPuzzleGameState::OnRep_SolvedRoomCount()
{
}
