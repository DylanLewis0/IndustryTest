// Fill out your copyright notice in the Description page of Project Settings.


#include "DecorComponent.h"

// Sets default values
ADecorComponent::ADecorComponent()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ADecorComponent::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ADecorComponent::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ADecorComponent::interact_Implementation() {
	
	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, TEXT("Decor Component Interacted with"));
	}
}
