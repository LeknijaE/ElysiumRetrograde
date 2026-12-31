// Fill out your copyright notice in the Description page of Project Settings.


#include "TimingComponent.h"

// Sets default values for this component's properties
UTimingComponent::UTimingComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UTimingComponent::ConfigureFromAbility(const FAbilityData& AbilityData)
{
	WindowDuration = AbilityData.TimingWindowLength;
	IdealTime = AbilityData.IdealTime;
	PerfectTolerance = AbilityData.PerfectTolerance;
	GoodTolerance = AbilityData.GoodTolerance;
}
void UTimingComponent::StartWindow()
{
	// Start the timing window, allowing input to be submitted
	bWindowActive = true;
	ElapsedTime = 0.0f;
	SetComponentTickEnabled(true);
	OnTimingStarted.Broadcast();
}

void UTimingComponent::SubmitInput()
{
	if (!bWindowActive)
	{
		return; // Ignore input if the timing window is not active
	}
	// Evaluate the timing and resolve the window
	Resolve(Evaluate());
}

void UTimingComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if (!bWindowActive) {
		// If the timing window is not active, we shouldn't be ticking
		return;
	}

	// Update the elapsed time
	ElapsedTime += DeltaTime;

	if (ElapsedTime >= WindowDuration)
	{
		// If the window duration has passed, resolve with a MISS
		Resolve(ETimingState::MISS);
	}

}

ETimingState UTimingComponent::Evaluate() const
{
	// Evaluate the timing based on the elapsed time and the ideal time
	const float Error = FMath::Abs(ElapsedTime - IdealTime);

	// Determine the timing state based on the error and the defined tolerances
	if (Error <= PerfectTolerance)
	{
		return ETimingState::PERFECT;
	}

	if (Error <= GoodTolerance)
	{
		return ETimingState::GOOD;
	}

	// Default case, should not be reached
	return ETimingState::MISS; 
}

void UTimingComponent::Resolve(ETimingState State) 
{
	// Resolve the timing window, broadcasting the result and disabling further input
	bWindowActive = false;
	SetComponentTickEnabled(false);
	OnTimingResolved.Broadcast(State);
}

float UTimingComponent::GetProgress() const
{
	// Returns the progress of the timing window as a normalized value between 0.0 and 1.0
	return FMath::Clamp(ElapsedTime / WindowDuration, 0.0f, 1.0f);
}

float UTimingComponent::SecondstoNormalized(float Seconds) const
{
	// Converts a time in seconds to a normalized value based on the window duration
	const float Duration = FMath::Max(WindowDuration, 0.001f);
	// Prevent division by zero by ensuring the duration is at least a small positive value
	return Seconds / Duration;
}

float UTimingComponent::GetDamageMultiplier(ETimingState State) const
{
	// Returns the damage multiplier based on the timing state
	switch (State)
	{
	case ETimingState::PERFECT:
		return PerfectDamageMultiplier;
	case ETimingState::GOOD:
		return GoodDamageMultiplier;
	default:
		return MissDamageMultiplier;
	}
}