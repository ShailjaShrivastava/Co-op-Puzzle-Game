#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable.h"
#include "PickupRelayCube.generated.h"

class ACoopPuzzleCharacter;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class COOPPUZZLE_API APickupRelayCube : public AActor, public IInteractable
{
    GENERATED_BODY()

public:
    APickupRelayCube();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    virtual void Interact_Implementation(APawn* InstigatorPawn) override;

    void SetCarrier(ACoopPuzzleCharacter* NewCarrier, USceneComponent* AttachTarget);
    void DropFromCarrier();

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TObjectPtr<UStaticMeshComponent> Mesh;

    UPROPERTY(ReplicatedUsing=OnRep_Carrier)
    TObjectPtr<ACoopPuzzleCharacter> Carrier;

    UFUNCTION()
    void OnRep_Carrier();
};
