
#include "BasePawn.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "Projectile.h"

// Sets default values
ABasePawn::ABasePawn()
{
 	// Set this pawn to call Tick() every frame.
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule Collider")); //Creating subobject of capsule component to be used in the scene
	RootComponent = CapsuleComp;

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Base Mesh")); //Creating subobject of base mesh
	BaseMesh->SetupAttachment(CapsuleComp); //Attaching base mesh to capsule component

	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Turret Mesh")); //Creating subobject of turret mesh
	TurretMesh->SetupAttachment(BaseMesh); //Attaching Turret mesh to the Tank's base mesh

	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Projectile Spawn Point")); //Creating subobject of Projectile Spawn Point
	ProjectileSpawnPoint->SetupAttachment(TurretMesh); //Attaching Projectile Spawn point to the turret mesh

}


void ABasePawn::RotateTurret(FVector LookAtTarget)
{
	FVector ToTarget = LookAtTarget - TurretMesh->GetComponentLocation(); 

	FRotator LookAtRotation = FRotator(0.f, ToTarget.Rotation().Yaw, 0.f);

	//To allow smooth rotation of turret according to speed and delta time
	TurretMesh->SetWorldRotation(FMath::RInterpTo(TurretMesh->GetComponentRotation(), LookAtRotation, UGameplayStatics::GetWorldDeltaSeconds(this), 15.f));
}

void ABasePawn::RotateBase(FVector LookAtTarget)
{
	FVector ToTarget = LookAtTarget - BaseMesh->GetComponentLocation(); 

	FRotator LookAtRotation = FRotator(0.f, ToTarget.Rotation().Yaw, 0.f);

	//To allow smooth rotation of enemy tank base according to speed and delta time
	BaseMesh->SetWorldRotation(FMath::RInterpTo(BaseMesh->GetComponentRotation(), LookAtRotation, UGameplayStatics::GetWorldDeltaSeconds(this), 15.f));
}

void ABasePawn::Fire()
{
	FVector ProjectileSpawnLocation = ProjectileSpawnPoint->GetComponentLocation();
	FRotator ProjectileSpawnRotation = ProjectileSpawnPoint->GetComponentRotation();
	//DrawDebugSphere(GetWorld(), ProjectileSpawnLocation, 25.f, 12, FColor::Red, false, 3.f);

	auto Projectile = GetWorld()->SpawnActor<AProjectile>(ProjectileClass, ProjectileSpawnLocation, ProjectileSpawnRotation); //To spawn the blueprint projectile in the game scene

	Projectile->SetOwner(this);
}

void ABasePawn::HandleDestruction()
{
	if(DeathParticles)
	{
		//Emits the Death Explosion effect in the game scene whenever instance of Tank or Tower pawn class is destroyed
		UGameplayStatics::SpawnEmitterAtLocation(this, DeathParticles, GetActorLocation(), GetActorRotation());

		
	}

	if(DeathSound)
	{
		//Plays Death Sound when an instance of Tank or Tower class is destroyed
		UGameplayStatics::PlaySoundAtLocation(this, DeathSound, GetActorLocation());
	}

	if(DeathCameraShakeClass)
	{
		//Shakes the camera when Tower or player Tank gets destroyed
		GetWorld()->GetFirstPlayerController()->ClientStartCameraShake(DeathCameraShakeClass);
	}
	 
}



