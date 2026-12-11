// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataTable.h"
#include "StyleSynergyStruct.generated.h"

USTRUCT(BlueprintType)
struct INDUSTRYTEST_API FStyleSynergyStruct : public FTableRowBase
{
	
	GENERATED_BODY()

	public:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Style Synergy")
	FGameplayTagContainer positiveSynergyStyles;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Style Synergy")
	FGameplayTagContainer negativeSynergyStyles;

};
