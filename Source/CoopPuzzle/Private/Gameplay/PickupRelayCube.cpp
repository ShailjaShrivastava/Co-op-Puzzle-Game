#include "Gameplay/PickupRelayCube.h"
#include "Components/StaticMeshComponent.h"
#include "Gameplay/CoopPuzzleCharacter.h"
#include "Net/UnrealNetwork.h"

APickupRelayCube::APickupRelayCube()
{
    bReplicates = true;
    SetReplicateMovement(true);

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    SetRootComponent(Mesh);
    Mesh->SetSimulatePhysics(true);
    Mesh->SetCollisionProfileName(TEXT("PhysicsActor"));
}

void APickupRelayCube::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(APickupRelayCube, Carrier);
}

void APickupRelayCube::Interact_Implementation(APawn* InstigatorPawn)
{
    ACoopPuzzleCharacter* Character = Cast<ACoopPuzzleCharacter>(InstigatorPawn);
    if (HasAuthority() && Character)
    {
        Character->AttachCube(this);
    }
}

void APickupRelayCube::SetCarrier(ACoopPuzzleCharacter* NewCarrier, USceneComponent* AttachTarget)
{
    if (!HasAuthority() || !AttachTarget)
    {
        return;
    }

    Carrier = NewCarrier;
    SetReplicateMovement(false);
    Mesh->SetSimulatePhysics(false);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    AttachToComponent(AttachTarget, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
    ForceNetUpdate();
    OnRep_Carrier();
}

void APickupRelayCube::DropFromCarrier()
{
    if (!HasAuthority())
    {
        return;
    }

    if (Carrier)
    {
        Carrier->ClearCarriedCube(this);
    }

    DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
    Carrier = nullptr;
    Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Mesh->SetSimulatePhysics(true);
    SetReplicateMovement(true);
    ForceNetUpdate();
    OnRep_Carrier();
}

void APickupRelayCube::OnRep_Carrier()
{
    if (!Carrier)
    {
        return;
    }

    SetReplicateMovement(false);
}
