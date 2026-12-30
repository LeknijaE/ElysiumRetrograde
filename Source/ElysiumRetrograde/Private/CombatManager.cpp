
#include "CombatManager.h"
#include "HealthComponent.h"
#include <Kismet/GameplayStatics.h>

ACombatManager::ACombatManager()
{
	
	// This class will not need the tick function
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ACombatManager::BeginPlay()
{
	Super::BeginPlay();

	// If PlayerActor is not set in the editor, default to the player pawn
	if (!PlayerActor)
	{
		PlayerActor = UGameplayStatics::GetPlayerPawn(this, 0);
	}
	
	// Check if PlayerActor and EnemyActor are set
	if (!PlayerActor || !EnemyActor)
	{
		UE_LOG(LogTemp, Error, TEXT("CombatManager: PlayerActor or EnemyActor is not set."));
		return;
	}

	// Find the TimingComponent and HealthComponents on the PlayerActor and EnemyActor
	TimingComponent = PlayerActor->FindComponentByClass<UTimingComponent>();
	PlayerHealthComponent = PlayerActor->FindComponentByClass<UHealthComponent>();
	EnemyHealthComponent = EnemyActor->FindComponentByClass<UHealthComponent>();

	// Check if the components were found
	if (TimingComponent)
	{
	   TimingComponent->OnTimingResolved.AddDynamic(this, &ACombatManager::HandleTimingResolved);
	}

	// Set initial combat state
	setState(ECombatState::StartBattle);
	setState(ECombatState::PlayerInput);

	
}

void ACombatManager::setState(ECombatState NewState)
{
	// If the new state is the same as the current state, do nothing
	if (NewState == currentState) {
		return;
	}

	// Update the current state and broadcast the state change event
	currentState = NewState;
	OnCombatStateChanged.Broadcast(NewState);
}


void ACombatManager::attackRequest()
{
	// Only allow attack requests if the current state is PlayerInput and the TimingComponent is valid
	if (currentState != ECombatState::PlayerInput || !TimingComponent)
	{
		return; // Ignore if not in PlayerInput state or TimingComponent is not set
	}

	// Transition to TimingExecution state and start the timing window
	setState(ECombatState::TimingExecution);
	TimingComponent->StartWindow();
}

void ACombatManager::HandleTimingResolved(ETimingState NewState)
{
	// Only handle timing resolution if the current state is TimingExecution
	if (currentState != ECombatState::TimingExecution)
	{
		return; // Ignore if not in TimingExecution state
	}

	const float Damage = BaseDamage * TimingComponent->GetDamageMultiplier(NewState);
	
	// Apply damage to the enemy's health component if it exists
	if (EnemyHealthComponent) {
		EnemyHealthComponent->loseHealth(Damage);
	}

	if (EnemyHealthComponent && EnemyHealthComponent->getHealthPerecent() <= 0.f) {

		// Transition to Victory state and apply damage to the enemy's health component if it exists
		setState(ECombatState::Victory);
	}
	else 
	{
		// Transition to EnemyTurn state and apply damage to the player's health component if it exists
		setState(ECombatState::Defeat);
	}
}
