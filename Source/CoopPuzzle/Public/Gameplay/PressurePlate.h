#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PressurePlate.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPressurePlateStateChanged, bool, bIsActive);

UCLASS()
class COOPPUZZLE_API APressurePlate : public AActor
{
    GENERATED_BODY()

public:
    APressurePlate();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintCallable, Category="Puzzle")
    bool IsActive() const { return bIsActive; }

    UPROPERTY(BlueprintAssignable)
    FPressurePlateStateChanged OnPlateStateChanged;

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TObjectPtr<UStaticMeshComponent> Mesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TObjectPtr<UBoxComponent> Trigger;

    UPROPERTY(ReplicatedUsing=OnRep_IsActive)
    bool bIsActive = false;

    UFUNCTION()
    void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    void HandleEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

    UFUNCTION()
    void OnRep_IsActive();

private:
    UPROPERTY()
    TArray<TObjectPtr<AActor>> Occupants;

    void RefreshActiveState();
};
