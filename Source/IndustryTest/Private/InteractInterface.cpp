// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractInterface.h"

// Fallback default implementation.
void IInteractInterface::interact_Implementation() {
	
	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Green ,TEXT("Object Interacted With"));
	}

}