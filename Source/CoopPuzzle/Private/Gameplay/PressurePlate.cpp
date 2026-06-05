#include "Gameplay/PressurePlate.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Net/UnrealNetwork.h"

APressurePlate::APressurePlate()
{
    bReplicates = true;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    SetRootComponent(Mesh);

    Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
    Trigger->SetupAttachment(GetRootComponent());
    Trigger->SetCollisionProfileName(TEXT("Trigger"));
    Trigger->OnComponentBeginOverlap.AddDynamic(this, &APressurePlate::HandleBeginOverlap);
    Trigger->OnComponentEndOverlap.AddDynamic(this, &APressurePlate::HandleEndOverlap);
}

void APressurePlate::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(APressurePlate, bIsActive);
}

void APressurePlate::HandleBeginOverlap(UPrimitiveComponent*, AActor* OtherActor, UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (HasAuthority() && OtherActor)
    {
        Occupants.AddUnique(OtherActor);
        RefreshActiveState();
    }
}

void APressurePlate::HandleEndOverlap(UPrimitiveComponent*, AActor* OtherActor, UPrimitiveComponent*, int32)
{
    if (HasAuthority() && OtherActor)
    {
        Occupants.Remove(OtherActor);
        RefreshActiveState();
    }
}

void APressurePlate::OnRep_IsActive()
{
    OnPlateStateChanged.Broadcast(bIsActive);
}

void APressurePlate::RefreshActiveState()
{
    const bool bNewActive = Occupants.Num() > 0;
    if (bIsActive != bNewActive)
    {
        bIsActive = bNewActive;
        OnRep_IsActive();
    }
}
