// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "DecorData.generated.h"

/**
 * 
 */
UCLASS()
class INDUSTRYTEST_API UDecorData : public UDataAsset
{
	GENERATED_BODY()

	public:
		UPROPERTY(EditDefaultsOnly, meta = (Categories = "Decor.Themes."))
		FGameplayTag style;
	
};
