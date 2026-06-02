#include "Gameplay/CoopPuzzleCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "EngineUtils.h"
#include "Gameplay/Interactable.h"
#include "Gameplay/PickupRelayCube.h"
#include "GameFramework/Controller.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"

ACoopPuzzleCharacter::ACoopPuzzleCharacter()
{
    bReplicates = true;
    bUseControllerRotationYaw = true;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(GetRootComponent());
    Camera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    Camera->bUsePawnControlRotation = true;

    BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BodyMesh"));
    BodyMesh->SetupAttachment(GetRootComponent());
    BodyMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -35.0f));
    BodyMesh->SetRelativeScale3D(FVector(0.55f, 0.55f, 1.1f));
    BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    BodyMesh->SetIsReplicated(true);

    HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HeadMesh"));
    HeadMesh->SetupAttachment(GetRootComponent());
    HeadMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 45.0f));
    HeadMesh->SetRelativeScale3D(FVector(0.42f, 0.42f, 0.42f));
    HeadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    HeadMesh->SetIsReplicated(true);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (CylinderMesh.Succeeded())
    {
        BodyMesh->SetStaticMesh(CylinderMesh.Object);
    }

    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (SphereMesh.Succeeded())
    {
        HeadMesh->SetStaticMesh(SphereMesh.Object);
    }

    CarryAnchor = CreateDefaultSubobject<USceneComponent>(TEXT("CarryAnchor"));
    CarryAnchor->SetupAttachment(Camera);
    CarryAnchor->SetRelativeLocation(FVector(120.0f, 0.0f, -30.0f));
}

void ACoopPuzzleCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ACoopPuzzleCharacter, CarriedCube);
}

void ACoopPuzzleCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ACoopPuzzleCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ACoopPuzzleCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &ACoopPuzzleCharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &ACoopPuzzleCharacter::LookUp);

    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &ACoopPuzzleCharacter::TryInteract);
    PlayerInputComponent->BindAction(TEXT("Drop"), IE_Pressed, this, &ACoopPuzzleCharacter::DropCarriedCube);
    PlayerInputComponent->BindAction(TEXT("HandOff"), IE_Pressed, this, &ACoopPuzzleCharacter::TryHandOffToNearbyPlayer);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
}

void ACoopPuzzleCharacter::TryInteract()
{
    if (AActor* Target = TraceInteractable())
    {
        ServerInteract(Target);
    }
}

void ACoopPuzzleCharacter::DropCarriedCube()
{
    ServerDropCarriedCube();
}

void ACoopPuzzleCharacter::HandOffCarriedCube(ACoopPuzzleCharacter* TargetCharacter)
{
    ServerHandOffCarriedCube(TargetCharacter);
}

void ACoopPuzzleCharacter::TryHandOffToNearbyPlayer()
{
    ServerHandOffCarriedCube(FindNearbyHandOffTarget());
}

bool ACoopPuzzleCharacter::AttachCube(APickupRelayCube* Cube)
{
    if (!HasAuthority() || CarriedCube || !Cube)
    {
        return false;
    }

    CarriedCube = Cube;
    Cube->SetCarrier(this, CarryAnchor);
    return true;
}

void ACoopPuzzleCharacter::ClearCarriedCube(APickupRelayCube* Cube)
{
    if (HasAuthority() && CarriedCube == Cube)
    {
        CarriedCube = nullptr;
    }
}

void ACoopPuzzleCharacter::ServerInteract_Implementation(AActor* TargetActor)
{
    if (TargetActor && TargetActor->GetClass()->ImplementsInterface(UInteractable::StaticClass()))
    {
        IInteractable::Execute_Interact(TargetActor, this);
    }
}

void ACoopPuzzleCharacter::ServerDropCarriedCube_Implementation()
{
    if (CarriedCube)
    {
        CarriedCube->DropFromCarrier();
        CarriedCube = nullptr;
    }
}

void ACoopPuzzleCharacter::ServerHandOffCarriedCube_Implementation(ACoopPuzzleCharacter* TargetCharacter)
{
    if (!CarriedCube || !TargetCharacter || TargetCharacter == this)
    {
        return;
    }

    if (FVector::DistSquared(GetActorLocation(), TargetCharacter->GetActorLocation()) > FMath::Square(250.0f))
    {
        return;
    }

    APickupRelayCube* CubeToTransfer = CarriedCube;
    CarriedCube = nullptr;

    if (!TargetCharacter->AttachCube(CubeToTransfer))
    {
        CarriedCube = CubeToTransfer;
        CubeToTransfer->SetCarrier(this, CarryAnchor);
    }
}

AActor* ACoopPuzzleCharacter::TraceInteractable() const
{
    if (!Camera)
    {
        return nullptr;
    }

    const FVector Start = Camera->GetComponentLocation();
    const FVector End = Start + Camera->GetForwardVector() * InteractionDistance;

    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(InteractionTrace), false, this);
    GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

    return Hit.GetActor();
}

ACoopPuzzleCharacter* ACoopPuzzleCharacter::FindNearbyHandOffTarget() const
{
    UWorld* World = GetWorld();
    if (!World)
    {
        return nullptr;
    }

    ACoopPuzzleCharacter* BestTarget = nullptr;
    float BestDistanceSquared = FMath::Square(250.0f);

    for (TActorIterator<ACoopPuzzleCharacter> It(World); It; ++It)
    {
        ACoopPuzzleCharacter* Candidate = *It;
        if (!Candidate || Candidate == this)
        {
            continue;
        }

        const float DistanceSquared = FVector::DistSquared(GetActorLocation(), Candidate->GetActorLocation());
        if (DistanceSquared < BestDistanceSquared)
        {
            BestTarget = Candidate;
            BestDistanceSquared = DistanceSquared;
        }
    }

    return BestTarget;
}

void ACoopPuzzleCharacter::MoveForward(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}

void ACoopPuzzleCharacter::MoveRight(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}

void ACoopPuzzleCharacter::Turn(float Value)
{
    AddControllerYawInput(Value);
}

void ACoopPuzzleCharacter::LookUp(float Value)
{
    AddControllerPitchInput(Value);
}
