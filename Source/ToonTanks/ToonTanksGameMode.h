// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ToonTanksGameMode.generated.h"

/**
 * 
 */
UCLASS()
class TOONTANKS_API AToonTanksGameMode : public AGameModeBase
{
	GENERATED_BODY()

	public:
	void ActorDied(AActor* DeadActor);

	protected:
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintImplementableEvent) //To display countdown to game start
	void StartGame();

	UFUNCTION(BlueprintImplementableEvent) //To end the game and display Win or Loss result on screen
	void GameOver(bool bWonGame);

	private:
	class ATank* Tank;
	class ATankPlayerController* TankPlayerController;

	bool GameWon;

	float StartDelay = 3.f;

	void HandleGameStart();

	int32 Targets = 0;
	
	int32 GetTargetCount();

	void TargetDestroyed();
	
	
};
