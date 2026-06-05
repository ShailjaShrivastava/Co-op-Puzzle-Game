#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPuzzlePlatform.generated.h"

class UStaticMeshComponent;

UCLASS()
class COOPPUZZLE_API AMovingPuzzlePlatform : public AActor
{
    GENERATED_BODY()

public:
    AMovingPuzzlePlatform();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintCallable, Category="Puzzle")
    void SetActive(bool bActive);

protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    TObjectPtr<UStaticMeshComponent> PlatformMesh;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Puzzle")
    FVector ActiveOffset = FVector(600.0f, 0.0f, 0.0f);

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Puzzle")
    float MoveSpeed = 250.0f;

    UPROPERTY(Replicated)
    bool bIsActive = false;

private:
    FVector InactiveLocation;
};
