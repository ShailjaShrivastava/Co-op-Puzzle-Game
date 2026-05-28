#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "CoopPuzzleGameState.generated.h"

UCLASS()
class COOPPUZZLE_API ACoopPuzzleGameState : public AGameStateBase
{
    GENERATED_BODY()

public:
    ACoopPuzzleGameState();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    void SetConnectedPlayerCount(int32 NewCount);

    UFUNCTION(BlueprintCallable, Category="Puzzle")
    int32 GetConnectedPlayerCount() const { return ConnectedPlayerCount; }

    UFUNCTION(BlueprintCallable, Category="Puzzle")
    int32 GetSolvedRoomCount() const { return SolvedRoomCount; }

    UFUNCTION(BlueprintCallable, Category="Puzzle")
    void SetSolvedRoomCount(int32 NewCount);

private:
    UPROPERTY(ReplicatedUsing=OnRep_ConnectedPlayerCount)
    int32 ConnectedPlayerCount = 0;

    UPROPERTY(ReplicatedUsing=OnRep_SolvedRoomCount)
    int32 SolvedRoomCount = 0;

    UFUNCTION()
    void OnRep_ConnectedPlayerCount();

    UFUNCTION()
    void OnRep_SolvedRoomCount();
};
