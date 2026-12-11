// Fill out your copyright notice in the Description page of Project Settings.


#include "DecorComponent.h"
#include "Engine/World.h"
#include "Engine/EngineTypes.h"
#include "UObject/ConstructorHelpers.h"
#include "DrawDebugHelpers.h"
#include "Components/PrimitiveComponent.h"

// Sets default values
UDecorComponent::UDecorComponent()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryComponentTick.bCanEverTick = true;

	following = false;
	interactorsInterface = nullptr;
	synergyCheckRadius = 300;

	static ConstructorHelpers::FObjectFinder<UDataTable> DataTableAsset(TEXT("/Game/Datatables/StyleSynergies.StyleSynergies"));

	synergyTable = DataTableAsset.Object;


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
	

	for (FOverlapResult& overlapDecor : checkNearbyDecor(synergyCheckRadius)) {

		UDecorComponent* foundComponent = Cast<UDecorComponent>(overlapDecor.GetComponent());

		if (foundComponent) {
			addNearbyDecor(foundComponent->decorConfig);
			foundComponent->addNearbyDecor(decorConfig);
		}

	}


}

// Called every frame
void UDecorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (following && interactorsInterface != nullptr) {
		
		GetOwner()->SetActorLocation(FMath::VInterpTo(GetOwner()->GetActorLocation(), interactorsInterface->getPositon(), DeltaTime, followSpeed), true);

	}



	//Prints the style to the screen for debugging purposes

	FVector center = GetComponentLocation();

	float halfHeight = GetScaledBoxExtent().Z;

	FVector textLocation = center + FVector(0, 0, halfHeight + 10);

	DrawDebugString(GetWorld(), textLocation, decorConfig->style.ToString(), nullptr, FColor::Purple, 0.0, true, 2.0);

}

void UDecorComponent::interact_Implementation(TScriptInterface<IInteractorInterface>& interactor) {

	interactor->getStopInteractionDelegate().BindUObject(this, &UDecorComponent::drop);
	
	UPrimitiveComponent* ownerRootMesh = Cast<UPrimitiveComponent>(GetOwner()->GetRootComponent());

	for (FOverlapResult& overlapDecor : checkNearbyDecor(synergyCheckRadius)) {

		UDecorComponent* foundComponent = Cast<UDecorComponent>(overlapDecor.GetComponent());

		if (foundComponent) {
			removeNearbyDecor(foundComponent->decorConfig);
			foundComponent->removeNearbyDecor(decorConfig);
		}

	}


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


//Called via delegate sent by an interactor.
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

		float zOffset = GetScaledBoxExtent().Z - GetRelativeLocation().Z;

		FVector finalDropPoint = FVector(dropLocation.X, dropLocation.Y, dropLocation.Z + zOffset);

		GetOwner()->SetActorLocation(finalDropPoint);

	}

	else{
		GetOwner()->SetActorLocation(endLocation);
	}


	for (FOverlapResult& overlapDecor : checkNearbyDecor(synergyCheckRadius)) {
		
		UDecorComponent* foundComponent = Cast<UDecorComponent>(overlapDecor.GetComponent());

		if (foundComponent) {
			addNearbyDecor(foundComponent->decorConfig);
			foundComponent->addNearbyDecor(decorConfig);
		}

	}



}

TArray<FOverlapResult> UDecorComponent::checkNearbyDecor(float radius) {
	
	FCollisionShape checkShape = FCollisionShape::MakeSphere(radius);

	TArray<FOverlapResult> decorOverlaps;
	
	FCollisionQueryParams parameters;
	parameters.AddIgnoredActor(GetOwner());

	bool hasHits = GetWorld()->OverlapMultiByChannel(decorOverlaps, GetOwner()->GetActorLocation(), FQuat::Identity, ECC_GameTraceChannel1, checkShape, parameters);

	return decorOverlaps;


}

void UDecorComponent::addNearbyDecor(TObjectPtr<UDecorData> newDecor) {
	
	FString styleString =  newDecor->style.ToString();

	int32 lastDotLocation;

	if (styleString.FindLastChar('.', lastDotLocation)) {
		
		FName rowName = FName(*styleString.RightChop(lastDotLocation + 1));

		FStyleSynergyStruct* foundRow = synergyTable->FindRow<FStyleSynergyStruct>(rowName, "Style look up");

		if (foundRow) {

			if (foundRow->positiveSynergyStyles.HasTag(decorConfig->style)) addSynergy(10);

			else if (foundRow->negativeSynergyStyles.HasTag(decorConfig->style)) removeSynergy(10);

		}

	}

}

void UDecorComponent::removeNearbyDecor(TObjectPtr<UDecorData> decorToRemove) {
	
	FString styleString = decorToRemove->style.ToString();

	int32 lastDotLocation;

	if (styleString.FindLastChar('.', lastDotLocation)) {

		FName rowName = FName(*styleString.RightChop(lastDotLocation + 1));

		FStyleSynergyStruct* foundRow = synergyTable->FindRow<FStyleSynergyStruct>(rowName, "Style look up");

		if (foundRow) {

			if (foundRow->positiveSynergyStyles.HasTag(decorConfig->style)) removeSynergy(10);

			else if (foundRow->negativeSynergyStyles.HasTag(decorConfig->style)) addSynergy(10);

		}

	}

}



void UDecorComponent::addSynergy(int8 synergyToAdd) {
	synergy += synergyToAdd;
	showDebugSynergy();
}

void UDecorComponent::removeSynergy(int8 synergyToRemove) {
	synergy -= synergyToRemove;
	showDebugSynergy();
}

void UDecorComponent::showDebugSynergy() {

	FVector center = GetComponentLocation();

	float halfHeight =  GetScaledBoxExtent().Z;

	FVector textLocation = center + FVector(0, 0, halfHeight);

	DrawDebugString(GetWorld(), textLocation, FString::FromInt(synergy), nullptr, FColor::Purple, 5.0, true, 2.0);


}