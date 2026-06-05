#include "Gameplay/ReplicatedDoor.h"
#include "Components/StaticMeshComponent.h"
#include "Net/UnrealNetwork.h"

AReplicatedDoor::AReplicatedDoor()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;

    DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
    SetRootComponent(DoorMesh);
}

void AReplicatedDoor::BeginPlay()
{
    Super::BeginPlay();
    ClosedLocation = GetActorLocation();
}

void AReplicatedDoor::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    const FVector Target = bIsOpen ? ClosedLocation + OpenOffset : ClosedLocation;
    SetActorLocation(FMath::VInterpTo(GetActorLocation(), Target, DeltaSeconds, MoveSpeed));
}

void AReplicatedDoor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AReplicatedDoor, bIsOpen);
}

void AReplicatedDoor::SetOpen(bool bOpen)
{
    if (HasAuthority() && bIsOpen != bOpen)
    {
        bIsOpen = bOpen;
        OnRep_IsOpen();
    }
}

void AReplicatedDoor::OnRep_IsOpen()
{
}
