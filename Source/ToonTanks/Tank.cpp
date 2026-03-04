
#include "Tank.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "TankPlayerController.h"

ATank::ATank()
{
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm")); //Creating subobject of Spring Arm which is responsible for attaching third person perspective camera to tank
	SpringArm->SetupAttachment(RootComponent); // Attaching spring arm component to Tank Capsule / Root Component

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera")); //Creating subobject of Camera which is responsible for third person perspective view
	Camera->SetupAttachment(SpringArm); // Attaching camera component to spring arm component
}

void ATank::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    //Calls Move function of the instance of this tank class every time an input corresponding to MoveForward Axis is pressed i.e W or S
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ATank::Move); 
    
    //Calls Turn function of the instance of this tank class every time an input corresponding to Turn Axis is pressed i.e A or D
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &ATank::Turn);

    //Calls Fire function of the instance of this tank class every time an input corresponding to Fire Action is pressed i.e Left Mouse Button
    PlayerInputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &ATank::Fire); 
}

void ATank::BeginPlay()
{
    Super::BeginPlay();

    TankPlayerController = Cast<ATankPlayerController>(UGameplayStatics::GetPlayerController(this, 0));

    
}


void ATank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    if(TankPlayerController)
    {
        FHitResult HitResult;
        TankPlayerController->GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, false, HitResult); //To be able to hover and interact with objects in the scene using mouse cursor

        //DrawDebugSphere(GetWorld(), HitResult.ImpactPoint, 25.f, 12, FColor::Red, false, -1.f);
        RotateTurret(HitResult.ImpactPoint); // To rotate tank turret according to mouse cursor movement
      
    }

}

void ATank::Move(float moveAmount)
{
    FVector DeltaLocation = FVector::ZeroVector;
    DeltaLocation.X = moveAmount * speed * UGameplayStatics::GetWorldDeltaSeconds(this);
    AddActorLocalOffset(DeltaLocation, true);
}

void ATank::Turn(float turnAmount)
{
    FRotator DeltaRotation = FRotator::ZeroRotator;
    DeltaRotation.Yaw = turnAmount * turnRate * UGameplayStatics::GetWorldDeltaSeconds(this);
    AddActorLocalRotation(DeltaRotation, true);
}

void ATank::HandleDestruction()
{
    Super::HandleDestruction();
    SetActorHiddenInGame(true);
    SetActorTickEnabled(false);
}
   
