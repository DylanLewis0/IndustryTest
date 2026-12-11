// Fill out your copyright notice in the Description page of Project Settings.


#include "DecorComponent.h"
#include "Components/PrimitiveComponent.h"

// Sets default values
UDecorComponent::UDecorComponent()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryComponentTick.bCanEverTick = true;

	following = false;
	interactorsInterface = nullptr;

	this->SetCollisionProfileName(TEXT("NoCollision"));
	this->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	this->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);

	this->SetCollisionResponseToChannel(ECollisionChannel::ECC_GameTraceChannel1, ECollisionResponse::ECR_Block);

}

// Called when the game starts or when spawned
void UDecorComponent::BeginPlay()
{
	Super::BeginPlay();

	scaleBoxToOwnerSize();
	
}

// Called every frame
void UDecorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (following && interactorsInterface != nullptr) {
		
		GetOwner()->SetActorLocation(FMath::VInterpTo(GetOwner()->GetActorLocation(), interactorsInterface->getPositon(), DeltaTime, followSpeed), true);

	}

}

void UDecorComponent::interact_Implementation(TScriptInterface<IInteractorInterface>& interactor) {
	
	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green, TEXT("Decor Component Interacted with"));
	}

	interactor->getStopInteractionDelegate().BindUObject(this, &UDecorComponent::drop);
	
	UPrimitiveComponent* ownerRootMesh = Cast<UPrimitiveComponent>(GetOwner()->GetRootComponent());

	interactorsInterface = interactor;
	following = true;


}

void UDecorComponent::scaleBoxToOwnerSize() {
	AActor* owner = GetOwner();

	if (!owner) return;

	UPrimitiveComponent* ownerMesh = Cast<UPrimitiveComponent>(owner->GetRootComponent());
	if (ownerMesh) {
		
		this->SetBoxExtent(ownerMesh->GetLocalBounds().BoxExtent);
		this->SetRelativeLocation(ownerMesh->GetLocalBounds().Origin);

	}

}

void UDecorComponent::drop() {
	following = false;
	interactorsInterface = nullptr;

	FVector startLocation = GetOwner()->GetActorLocation();
	FVector endLocation = startLocation - FVector(0,0,1000);

	FHitResult hit;
	FCollisionQueryParams queryParameters;

	queryParameters.AddIgnoredActor(GetOwner());

	bool hasHit = GetWorld()->LineTraceSingleByChannel(hit, startLocation, endLocation, ECollisionChannel::ECC_Visibility, queryParameters);

	float halfHeight = GetScaledBoxExtent().Z;

	if (hasHit) {
		FVector dropLocation = hit.Location;

		GetOwner()->SetActorLocation(dropLocation + halfHeight);
	}

	else{
		GetOwner()->SetActorLocation(endLocation);
	}

}