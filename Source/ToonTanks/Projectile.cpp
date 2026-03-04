// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"

// Sets default values
AProjectile::AProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Projectile Mesh")); //Creating Subobject of projectile mesh
	RootComponent = ProjectileMesh;

	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Projectile Movement Component")); //To allow movement of the projectile
	ProjectileMovementComponent->MaxSpeed = 1300.f;
	ProjectileMovementComponent->InitialSpeed = 1300.f; 

	TrailParticles = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("Projectile Trail"));
	TrailParticles->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AProjectile::BeginPlay()
{
	Super::BeginPlay();

	//Calls OnHit function of the instance of this class whenever a hit event/collision occurs with the projectile mesh
	ProjectileMesh->OnComponentHit.AddDynamic(this, &AProjectile::OnHit); 

	
}

// Called every frame
void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	auto MyOwner = GetOwner(); //Get the owner of this projectile i.e Tank or Tower

	if(MyOwner==nullptr)
	{
		Destroy(); 
		return;
	}

	auto MyOwnerInstigator = MyOwner->GetInstigatorController(); 
	auto DamageTypeClass = UDamageType::StaticClass();

	if(OtherActor && OtherActor!=this && OtherActor!=MyOwner)
	{
		if(HitSound)
		{
			//Plays Hit Sound when the projectile hits another actor
			UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation());
		}
		
		//Applies certain amount of Damage to the Actor/Pawn that is hit by this projectile
		UGameplayStatics::ApplyDamage(OtherActor, Damage, MyOwnerInstigator, this, DamageTypeClass);

		if(HitParticles)
		{
			//Emits the Hit smoke effect in the game scene whenever instance of this projectile class hits/collides with another actor
			UGameplayStatics::SpawnEmitterAtLocation(this, HitParticles, GetActorLocation(), GetActorRotation());	
		}

		if(HitCameraShakeClass)
		{
			//Shakes the camera when projectile hits another actor
			GetWorld()->GetFirstPlayerController()->ClientStartCameraShake(HitCameraShakeClass);
		}
		 
	}

	Destroy();
}

