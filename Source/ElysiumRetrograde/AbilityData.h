#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "AbilityData.generated.h"

USTRUCT(BlueprintType)
struct FAbilityData : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText AbililtyName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BaseDamageMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TimingWindowLength = 1.25f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float IdealTime = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float PerfectTolerance = 0.08f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float GoodTolerance = 0.25f;

};
