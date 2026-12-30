
#include "HealthComponent.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.
	PrimaryComponentTick.bCanEverTick = true;

}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	// Call the base class
	Super::BeginPlay();
	currentHealth = maxHealth;
	OnHealthChanged.Broadcast(currentHealth, maxHealth);
	
}

float UHealthComponent::getHealthPerecent() const
{
	// Return the health percentage, ensuring that maxHealth is greater than 0 to avoid division by zero
	return maxHealth > 0.f ? currentHealth / maxHealth : 0.f;
}

void UHealthComponent::loseHealth(float Amount)
{	
	// Call the base class
	if (Amount <= 0.f || currentHealth <= 0.f)
	{
		return;
	}

	// Clamp the current health between 0 and maxHealth, then broadcast the health change event
	currentHealth = FMath::Clamp(currentHealth - Amount, 0.f, maxHealth);
	OnHealthChanged.Broadcast(currentHealth, maxHealth);

	// If the current health is less than or equal to 0, broadcast the death event
	if (currentHealth <= 0.f)
	{
		OnDeath.Broadcast();
	}
}
