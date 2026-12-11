// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InteractorInterface.h"
#include "IndustryTestPlayer.generated.h"

class UCameraComponent;

UCLASS(Blueprintable, BlueprintType)
class INDUSTRYTEST_API AIndustryTestPlayer : public ACharacter, public IInteractorInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AIndustryTestPlayer();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION(BlueprintCallable, Category = "Action")
	void attemptInteract();

	virtual FOnStopInteraction& getStopInteractionDelegate();

	virtual FVector getPositon() override;

private:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* fpCamera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interact", meta = (AllowPrivateAccess = "true"))
	float interactReach;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interact", meta = (AllowPrivateAccess = "true"))
	USceneComponent* grabLocation;

	FOnStopInteraction onStopInteraction;

};
