// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyTank.h"
#include "Tank.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

void AEnemyTank::BeginPlay()
{
    Super::BeginPlay();

    PlayerTank = Cast<ATank>(UGameplayStatics::GetPlayerPawn(this, 0)); //Getting instance of Tank pawn which is auto possessed by the player

    //Setting up fire rate/time interval between each consecutive projectile fired by Enemy Tank
    GetWorldTimerManager().SetTimer(FireRateTimerHandle, this, &AEnemyTank::CheckFireCondition, FireRate, true);
}

void AEnemyTank::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    float Distance = FVector::Dist(GetActorLocation(), PlayerTank->GetActorLocation()); // Getting distance between Tower and Tank
         
    if(WithinFiringRange(Distance)) 
    {
        RotateTurret(PlayerTank->GetActorLocation()); //Rotate Enemy Tank's turret to face the Player tank
        if (bIsEnemyCharging)
        {
            RotateBase(PlayerTank->GetActorLocation());
        }
    }

    if(WithinRotationRange(Distance)) // Enemy Tank detects Player and rotates to face in direction of the player
    {
        RotateTurret(PlayerTank->GetActorLocation());        
        RotateBase(PlayerTank->GetActorLocation());        
    }

    if(WithinMovingRange(Distance)) // Enemy Tank Starts moving towards player
    {      
        RotateBase(PlayerTank->GetActorLocation());
        Move();
    }
  
      
}

void AEnemyTank::CheckFireCondition()
{  
    float Distance = FVector::Dist(GetActorLocation(), PlayerTank->GetActorLocation());  
    if(WithinFiringRange(Distance)) // Enemy Tank Starts Firing
    {
        Fire();
    }
}

bool AEnemyTank::WithinFiringRange(float Distance)
{
    if(PlayerTank) // If Tank is present in the scene
    {
        
        if(Distance<=FireRange) //If Player tank is in attack range Enemy Tank
        {
            return true;
        }
    }
    return false;   
}

bool AEnemyTank::WithinMovingRange(float Distance) 
{
    if(PlayerTank)
    {
        
        if(Distance<=MoveRange && Distance>FireRange) //If Player tank is in moving range of Enemy Tank
        {
            return true;
        }
    }
    return false;
}

bool AEnemyTank::WithinRotationRange(float Distance) 
{
    if(PlayerTank)
    {       
        if(Distance<=RotationRange && Distance>MoveRange) //If Player tank is in detection range of Enemy Tank
        {
            return true;
        }
    }
    return false;
}

void AEnemyTank::Move() //Moving the Enemy Tank Towards Player Tank
{
    if (!PlayerTank) return;

    FVector CurrentLocation = GetActorLocation();
    FVector TargetLocation = PlayerTank->GetActorLocation();

    // Ignore Z movement
    TargetLocation.Z = CurrentLocation.Z;

    FVector NewLocation = FMath::VInterpTo(CurrentLocation, TargetLocation, UGameplayStatics::GetWorldDeltaSeconds(this), speed);

    SetActorLocation(NewLocation);
}

void AEnemyTank::HandleDestruction()
{
    Super::HandleDestruction();
    Destroy();
}

