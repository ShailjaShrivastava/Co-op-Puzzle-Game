#include "Gameplay/MovingPuzzlePlatform.h"
#include "Components/StaticMeshComponent.h"
#include "Net/UnrealNetwork.h"

AMovingPuzzlePlatform::AMovingPuzzlePlatform()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;

    PlatformMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlatformMesh"));
    SetRootComponent(PlatformMesh);
    PlatformMesh->SetIsReplicated(true);
}

void AMovingPuzzlePlatform::BeginPlay()
{
    Super::BeginPlay();
    InactiveLocation = GetActorLocation();
}

void AMovingPuzzlePlatform::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    const FVector TargetLocation = bIsActive ? InactiveLocation + ActiveOffset : InactiveLocation;
    SetActorLocation(FMath::VInterpConstantTo(GetActorLocation(), TargetLocation, DeltaSeconds, MoveSpeed));
}

void AMovingPuzzlePlatform::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AMovingPuzzlePlatform, bIsActive);
}

void AMovingPuzzlePlatform::SetActive(bool bActive)
{
    if (HasAuthority())
    {
        bIsActive = bActive;
    }
}
