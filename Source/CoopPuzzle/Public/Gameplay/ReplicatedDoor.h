#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ReplicatedDoor.generated.h"

class UStaticMeshComponent;

UCLASS()
class COOPPUZZLE_API AReplicatedDoor : public AActor
{
    GENERATED_BODY()

public:
    AReplicatedDoor();

    virtual void Tick(float DeltaSeconds) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintCallable, Category="Puzzle")
    void SetOpen(bool bOpen);

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TObjectPtr<UStaticMeshComponent> DoorMesh;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Puzzle")
    FVector OpenOffset = FVector(0.0f, 0.0f, 300.0f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Puzzle")
    float MoveSpeed = 6.0f;

    UPROPERTY(ReplicatedUsing=OnRep_IsOpen)
    bool bIsOpen = false;

    UFUNCTION()
    void OnRep_IsOpen();

private:
    FVector ClosedLocation;
};
