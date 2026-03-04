// Fill out your copyright notice in the Description page of Project Settings.


#include "Tower.h"
#include "Tank.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

void ATower::BeginPlay()
{
    Super::BeginPlay();

    Tank = Cast<ATank>(UGameplayStatics::GetPlayerPawn(this, 0)); //Getting instance of Tank pawn which is auto possessed by the player

    //Setting up fire rate/time interval between each consecutive projectile fired by tower
    GetWorldTimerManager().SetTimer(FireRateTimerHandle, this, &ATower::CheckFireCondition, FireRate, true);
}

void ATower::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
         
    if(WithinRange()) 
    {
        RotateTurret(Tank->GetActorLocation()); //Rotate Tower's turret to face the tank
    }
  
      
}

void ATower::CheckFireCondition()
{    
    if(WithinRange())
    {
        Fire();
    }
}

bool ATower::WithinRange()
{
    if(Tank) // If Tank is present in the scene
    {
        float Distance = FVector::Dist(GetActorLocation(), Tank->GetActorLocation()); // Getting distance between Tower and Tank
        if(Distance<=FireRange) //If tank is in range of tower
        {
            return true;
        }
    }
    return false;   
}

void ATower::HandleDestruction()
{
    Super::HandleDestruction();
    Destroy();
}

