
#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "Tank.generated.h"

/**
 * 
 */
UCLASS()
class TOONTANKS_API ATank : public ABasePawn
{
	GENERATED_BODY()

	public:
	ATank();

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void HandleDestruction();

	// Called every frame
	virtual void Tick(float DeltaTime) override; 

	protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	private:
	UPROPERTY(VisibleAnywhere, Category = "Components") 
	class USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, Category = "Components") 
	class UCameraComponent* Camera; 

	UPROPERTY(EditAnywhere, Category = "Movement")
	float speed = 200.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float turnRate = 50.f;

	void Move(float moveAmount);

	void Turn(float turnAmount);

	class ATankPlayerController* TankPlayerController;

		
};
