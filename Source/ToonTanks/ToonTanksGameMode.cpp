// Fill out your copyright notice in the Description page of Project Settings.


#include "ToonTanksGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Tank.h"
#include "Tower.h"
#include "EnemyTank.h"
#include "TankPlayerController.h"

void AToonTanksGameMode::BeginPlay()
{
    Super::BeginPlay();

    HandleGameStart();

    
}

void AToonTanksGameMode::HandleGameStart()
{
    Targets = GetTargetCount();
    Tank = Cast<ATank>(UGameplayStatics::GetPlayerPawn(this,0));
    TankPlayerController = Cast<ATankPlayerController>(UGameplayStatics::GetPlayerController(this, 0));

    StartGame();

    //Adding a certain amount of delay after game starts before the player can control the tank
    if(TankPlayerController) 
    {
        TankPlayerController->SetPlayerEnabledState(false);

        FTimerHandle PlayerEnableTimerHandle;

        //To call the function to enable the tank player when timer is over
        FTimerDelegate PlayerEnableTimerDelegate = FTimerDelegate::CreateUObject(TankPlayerController, &ATankPlayerController::SetPlayerEnabledState, true);

        GetWorldTimerManager().SetTimer(PlayerEnableTimerHandle, PlayerEnableTimerDelegate, StartDelay, false);
    }

}

int32 AToonTanksGameMode::GetTargetCount()
{
    TArray<AActor*> Towers;  
    UGameplayStatics::GetAllActorsOfClass(this, ATower::StaticClass(), Towers); //Getting all instances of Tower class from the Game world

    TArray<AActor*> EnemyTanks;
    UGameplayStatics::GetAllActorsOfClass(this, AEnemyTank::StaticClass(), EnemyTanks); //Getting all instances of Enemy Tank class from the Game world

    return Towers.Num() + EnemyTanks.Num();
}

void AToonTanksGameMode::ActorDied(AActor* DeadActor)
{
    if(DeadActor==Tank)
    {
        Tank->HandleDestruction();
        if(TankPlayerController)
        {           
            TankPlayerController->SetPlayerEnabledState(false); //Disabling Movement and firing input for tank
        }
        GameOver(false); //Game has been lost
    }

    else if(ATower* DestroyedTower = Cast<ATower>(DeadActor))
    {
        DestroyedTower->HandleDestruction();
        TargetDestroyed();
        
    }

    else if(AEnemyTank* DestroyedEnemyTank = Cast<AEnemyTank>(DeadActor))
    {
        DestroyedEnemyTank->HandleDestruction(); 
        TargetDestroyed();      
    }

    FTimerDelegate TimerDel = FTimerDelegate::CreateUObject(this, &AToonTanksGameMode::BeginPlay);
}

void AToonTanksGameMode::TargetDestroyed()
{
    --Targets;
    if(Targets<=0)
    {
        GameOver(true); //Game has been won
    }
}