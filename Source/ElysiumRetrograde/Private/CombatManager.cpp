
#include "CombatManager.h"
#include "HealthComponent.h"
#include "Kismet/GameplayStatics.h"

ACombatManager::ACombatManager()
{
	
	// This class will not need the tick function
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ACombatManager::BeginPlay()
{
	Super::BeginPlay();

	// Delay the initialization to ensure that all actors and components are fully initialized
	GetWorldTimerManager().SetTimerForNextTick(this, &ACombatManager::InitializeCombat);
	
}

void ACombatManager::InitializeCombat()
{
	if (bInitialized)
	{
		return; // Already initialized
	}

	if (!PlayerActor)
	{
		UE_LOG(LogTemp, Error, TEXT("CombatManager: PlayerActor is not set."));
		PlayerActor = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	}

	// Ensure PlayerActor and EnemyActor are valid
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

	// Check if the health components were found and bind to their death events
	if (PlayerHealthComponent)
	{
		PlayerHealthComponent->OnDeath.AddDynamic(this, &ACombatManager::HandlePlayerDeath);
	}

	if (EnemyHealthComponent)
	{
		EnemyHealthComponent->OnDeath.AddDynamic(this, &ACombatManager::HandleEnemyDeath);
	}

	setState(ECombatState::StartBattle);
	setState(ECombatState::PlayerInput);

	bInitialized = true;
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


void ACombatManager::attackRequest(FName AbilityRowName)
{

	if (!bInitialized)
	{
		UE_LOG(LogTemp, Warning, TEXT("CombatManager: Not initialized yet. Attempting to initialize."));
		InitializeCombat();
	}

	// Only allow attack requests if the current state is PlayerInput and the TimingComponent is valid
	if (currentState != ECombatState::PlayerInput || !TimingComponent)
	{
		return; // Ignore if not in PlayerInput state or TimingComponent is not set
	}

	if (AbilityDataTable)
	{
		static const FString ContextString(TEXT("Ability Lookup"));
		const FAbilityData* AbilityRow = AbilityDataTable->FindRow<FAbilityData>(AbilityRowName, ContextString);

			if (AbilityRow)
			{
				CurrentAbilityDamageMultiplier = AbilityRow->BaseDamageMultiplier;
				TimingComponent->ConfigureFromAbility(*AbilityRow);
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("CombatManager: Could not find ability row '%s' in AbilityDataTable"), *AbilityRowName.ToString());
				CurrentAbilityDamageMultiplier = 1.0f;
			}
	}
	else
	{
		CurrentAbilityDamageMultiplier = 1.0f;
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

	const float Damage = BaseDamage * CurrentAbilityDamageMultiplier * TimingComponent->GetDamageMultiplier(NewState);
	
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
		setState(ECombatState::EnemyTurn);

		// Delay the enemy's turn using a timer
		GetWorldTimerManager().SetTimer(
			EnemyTurnTimerHandle,
			this,
			&ACombatManager::ExecuteEnemyTurn,
			EnemyTurnDelay,false
		);
	}
}

void ACombatManager::ExecuteEnemyTurn()
{
	if (currentState != ECombatState::EnemyTurn)
	{
		return; // Ignore if not in EnemyTurn state
	}

	// Apply damage to the player's health component if it exists
	if (PlayerHealthComponent) 
	{
		PlayerHealthComponent->loseHealth(enemyDamage);
	}

	if (currentState == ECombatState::EnemyTurn)
	{
		// Transition back to PlayerInput state after the enemy's turn
		setState(ECombatState::PlayerInput);
	}
}

void ACombatManager::HandlePlayerDeath()
{
	// Clear any pending enemy turn timers
	GetWorldTimerManager().ClearTimer(EnemyTurnTimerHandle); 

	// Transition to Defeat state when the player dies
	setState(ECombatState::Defeat);
}

void ACombatManager::HandleEnemyDeath()
{
	// Clear any pending enemy turn timers
	GetWorldTimerManager().ClearTimer(EnemyTurnTimerHandle); 

	// Transition to Victory state when the enemy dies
	setState(ECombatState::Victory);
}