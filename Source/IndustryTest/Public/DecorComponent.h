// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/BoxComponent.h"
#include "InteractInterface.h"
#include "DecorData.h"
#include "Engine/OverlapResult.h"
#include "StyleSynergyStruct.h"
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

	virtual void interact_Implementation(TScriptInterface<IInteractorInterface>& interactor) override;

	void scaleBoxToOwnerSize();

	void drop();

	TArray<FOverlapResult> checkNearbyDecor(float radius);

	void addNearbyDecor(TObjectPtr<UDecorData> newDecor);

	void removeNearbyDecor(TObjectPtr<UDecorData> decorToRemove);

	void addSynergy(int8 synergyToAdd);

	void removeSynergy(int8 synergyToRemove);

	void showDebugSynergy();



private: 
	
	int8 synergy;

	bool following;

	TScriptInterface<IInteractorInterface> interactorsInterface;

	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, meta = (AllowPrivateAccess = "true"))
	float followSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"), Category = "Data")
	TObjectPtr<UDecorData> decorConfig;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Synergy", meta = (AllowPrivateAccess = "true"))
	float synergyCheckRadius;
	UDataTable* synergyTable;


};
