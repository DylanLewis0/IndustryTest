// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractorInterface.h"
#include "InteractInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(BlueprintType)
class UInteractInterface : public UInterface
{
	GENERATED_BODY()
};

// Used for any object that can be interacted with.
class INDUSTRYTEST_API IInteractInterface
{
	GENERATED_BODY()
public:
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category= "Interactable")
	void interact(TScriptInterface<IInteractorInterface>& interactor);
};
