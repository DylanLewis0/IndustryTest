// Fill out your copyright notice in the Description page of Project Settings.


#include "IndustryTestPlayer.h"
#include "Camera/CameraComponent.h"
#include "InteractInterface.h"


// Sets default values
AIndustryTestPlayer::AIndustryTestPlayer()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	interactReach = 0;

}

// Called when the game starts or when spawned
void AIndustryTestPlayer::BeginPlay()
{
	Super::BeginPlay();

	fpCamera = FindComponentByClass<UCameraComponent>();
	
}

// Called every frame
void AIndustryTestPlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AIndustryTestPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AIndustryTestPlayer::attemptInteract() {
	if (!this->fpCamera) return;

	FVector startLocation = fpCamera->GetComponentLocation();
	FVector direction = fpCamera->GetForwardVector();
	FVector endLocation = (direction * interactReach) + startLocation;

	FHitResult hit;
	FCollisionQueryParams queryParameters;

	queryParameters.AddIgnoredActor(this);

	bool hasHit = GetWorld()->LineTraceSingleByChannel(hit, startLocation, endLocation, ECollisionChannel::ECC_GameTraceChannel1, queryParameters);

	if (hasHit) {
		UPrimitiveComponent* hitComponent = hit.GetComponent();

		if (hitComponent && hitComponent->Implements<UInteractInterface>()) {
			IInteractInterface::Execute_interact(hitComponent);

		}
	}
}

