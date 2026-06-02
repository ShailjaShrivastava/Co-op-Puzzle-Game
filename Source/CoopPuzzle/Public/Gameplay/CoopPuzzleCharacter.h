#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CoopPuzzleCharacter.generated.h"

class APickupRelayCube;
class UCameraComponent;
class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class COOPPUZZLE_API ACoopPuzzleCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ACoopPuzzleCharacter();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

    UFUNCTION(BlueprintCallable, Category="Interaction")
    void TryInteract();

    UFUNCTION(BlueprintCallable, Category="Interaction")
    void DropCarriedCube();

    UFUNCTION(BlueprintCallable, Category="Interaction")
    void HandOffCarriedCube(ACoopPuzzleCharacter* TargetCharacter);

    UFUNCTION(BlueprintCallable, Category="Interaction")
    void TryHandOffToNearbyPlayer();

    bool AttachCube(APickupRelayCube* Cube);
    void ClearCarriedCube(APickupRelayCube* Cube);

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> Camera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Presentation")
    TObjectPtr<UStaticMeshComponent> BodyMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Presentation")
    TObjectPtr<UStaticMeshComponent> HeadMesh;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Interaction")
    float InteractionDistance = 350.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Interaction")
    TObjectPtr<USceneComponent> CarryAnchor;

    UPROPERTY(Replicated)
    TObjectPtr<APickupRelayCube> CarriedCube;

    UFUNCTION(Server, Reliable)
    void ServerInteract(AActor* TargetActor);

    UFUNCTION(Server, Reliable)
    void ServerDropCarriedCube();

    UFUNCTION(Server, Reliable)
    void ServerHandOffCarriedCube(ACoopPuzzleCharacter* TargetCharacter);

private:
    AActor* TraceInteractable() const;
    ACoopPuzzleCharacter* FindNearbyHandOffTarget() const;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
};
