#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PuzzleRoomManager.generated.h"

class AMovingPuzzlePlatform;
class APressurePlate;
class AReplicatedDoor;
class USceneComponent;

UCLASS()
class COOPPUZZLE_API APuzzleRoomManager : public AActor
{
    GENERATED_BODY()

public:
    APuzzleRoomManager();

    virtual void BeginPlay() override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintCallable, Category="Puzzle")
    bool IsSolved() const { return bIsSolved; }

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Puzzle")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Puzzle")
    TArray<TObjectPtr<APressurePlate>> RequiredPlates;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Puzzle")
    TObjectPtr<AReplicatedDoor> ExitDoor;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Puzzle")
    TObjectPtr<AMovingPuzzlePlatform> LinkedPlatform;

    UPROPERTY(ReplicatedUsing=OnRep_IsSolved)
    bool bIsSolved = false;

    UFUNCTION()
    void HandlePlateStateChanged(bool bIsActive);

    UFUNCTION()
    void OnRep_IsSolved();

private:
    void RecomputeSolvedState();
};
