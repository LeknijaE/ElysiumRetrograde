// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AbilityData.h"
#include "TimingComponent.generated.h"


UENUM(BlueprintType)
enum class ETimingState : uint8
{ 
	MISS, GOOD, PERFECT
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTimingStateChanged, ETimingState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTimingStarted);
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )

class ELYSIUMRETROGRADE_API UTimingComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UTimingComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Event triggered when the timing window starts
	UPROPERTY(BlueprintAssignable, Category = "Timing")
	FOnTimingStarted OnTimingStarted;

	// Start the timing window, allowing input to be submitted
	UFUNCTION(BlueprintCallable, Category = "Timing")
	void StartWindow();

	UFUNCTION(BlueprintCallable, Category = "Timing")
	void ConfigureFromAbility(const FAbilityData& AbilityData);

	// Submit input for evaluation. If the timing window is not active, this will have no effect.
	UFUNCTION(BlueprintCallable, Category = "Timing")
	void SubmitInput();

	// Event triggered when the timing window is resolved, either by input submission or by the window closing automatically
	UPROPERTY(BlueprintAssignable, Category = "Timing")
	FOnTimingStateChanged OnTimingResolved;

	// Seconds before the window closes automatically if no input is submitted
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timing", meta = (ClampMin = "0.1"))
	float WindowDuration = 1.0f;

	// Seconds after the window opens that is considered the ideal time to submit input
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timing", meta = (ClampMin = "0.0"))
	float IdealTime = 1.0f;

	// Seconds after the ideal time that is considered a "perfect" input
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timing", meta = (ClampMin = "0.0"))
	float PerfectTolerance = 0.08f;

	// Seconds after the ideal time that is considered a "good" input
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timing", meta = (ClampMin = "0.0"))
	float GoodTolerance = 0.25f;

	// Returns the progress of the timing window as a normalized value between 0.0 and 1.0
	UFUNCTION(BlueprintPure, Category = "Timing")
	float GetProgress() const;

	// Converts a time in seconds to a normalized value based on the window duration
	UFUNCTION(BlueprintPure, Category = "Timing")
	float SecondstoNormalized(float Seconds) const;

	// Converts a normalized value to a time in seconds based on the window duration
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timing|Damage", meta = (ClampMin = "0.0"))
	float PerfectDamageMultiplier = 1.5f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timing|Damage", meta = (ClampMin = "0.0"))
	float GoodDamageMultiplier = 1.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timing|Damage", meta = (ClampMin = "0.0"))
	float MissDamageMultiplier = 0.0f;

	// Returns the damage multiplier based on the timing state
	UFUNCTION(BlueprintPure, Category = "Timing")
	float GetDamageMultiplier(ETimingState State) const;


protected:
	bool bWindowActive = false;
	float ElapsedTime = 0.0f;

	ETimingState Evaluate() const;
	void Resolve(ETimingState State);
		
};
