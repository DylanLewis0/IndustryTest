// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "InteractInterface.h"
#include "DecorComponent.generated.h"

UCLASS(ClassGroup = (Decor), meta=(BlueprintSpawnableComponent), DisplayName = "Decor Component")
class INDUSTRYTEST_API UDecorComponent : public UBoxComponent, public IInteractInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	UDecorComponent();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;



public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	virtual void interact_Implementation() override;

	void scaleBoxToOwnerSize();

};
