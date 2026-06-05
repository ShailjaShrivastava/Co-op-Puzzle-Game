#include "Gameplay/PuzzleRoomManager.h"
#include "Gameplay/MovingPuzzlePlatform.h"
#include "Gameplay/PressurePlate.h"
#include "Gameplay/ReplicatedDoor.h"
#include "Components/SceneComponent.h"
#include "Net/UnrealNetwork.h"

APuzzleRoomManager::APuzzleRoomManager()
{
    bReplicates = true;
    bAlwaysRelevant = true;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);
}

void APuzzleRoomManager::BeginPlay()
{
    Super::BeginPlay();

    if (HasAuthority())
    {
        for (APressurePlate* Plate : RequiredPlates)
        {
            if (Plate)
            {
                Plate->OnPlateStateChanged.AddDynamic(this, &APuzzleRoomManager::HandlePlateStateChanged);
            }
        }

        RecomputeSolvedState();
    }
}

void APuzzleRoomManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(APuzzleRoomManager, bIsSolved);
}

void APuzzleRoomManager::HandlePlateStateChanged(bool)
{
    RecomputeSolvedState();
}

void APuzzleRoomManager::OnRep_IsSolved()
{
}

void APuzzleRoomManager::RecomputeSolvedState()
{
    bool bAllPlatesActive = RequiredPlates.Num() > 0;
    for (const APressurePlate* Plate : RequiredPlates)
    {
        bAllPlatesActive = bAllPlatesActive && Plate && Plate->IsActive();
    }

    if (bIsSolved != bAllPlatesActive)
    {
        bIsSolved = bAllPlatesActive;
        OnRep_IsSolved();
    }

    if (ExitDoor)
    {
        ExitDoor->SetOpen(bIsSolved);
    }

    if (LinkedPlatform)
    {
        LinkedPlatform->SetActive(bIsSolved);
    }
}
