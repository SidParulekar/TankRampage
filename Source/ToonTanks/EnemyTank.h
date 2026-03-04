// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "EnemyTank.generated.h"

/**
 * 
 */
UCLASS()
class TOONTANKS_API AEnemyTank : public ABasePawn
{
	GENERATED_BODY()

	public:
	virtual void Tick(float DeltaTime) override;	

	void HandleDestruction();

	protected:	
	virtual void BeginPlay() override;

	private:
	class ATank* PlayerTank;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float FireRange = 500.f;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float MoveRange = 1000.f;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float RotationRange = 1500.f;

	FTimerHandle FireRateTimerHandle;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	float FireRate = 2.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float speed = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Charging", meta = (AllowPrivateAccess = true))
	bool bIsEnemyCharging = false;

	void Move();

	void CheckFireCondition();

	bool WithinFiringRange(float Distance);

	bool WithinMovingRange(float Distance);

	bool WithinRotationRange(float Distance);
	
};
