#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimingComponent.h"
#include "AbilityData.h"
#include "CombatManager.generated.h"

class UHealthComponent;

UENUM(BlueprintType)
enum class ECombatState : uint8
{
	StartBattle,
	PlayerInput,
	TimingExecution,
	EnemyTurn,
	Victory,
	Defeat
};

// Event triggered when the combat state changes
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCombatStateChanged, ECombatState, NewState);

UCLASS()
class ELYSIUMRETROGRADE_API ACombatManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACombatManager();

	// Current state of the combat
	UPROPERTY(EditAnywhere, Category = "Combat")
	TObjectPtr<AActor> PlayerActor;

	UPROPERTY(EditAnywhere, Category = "Combat")
	TObjectPtr<AActor> EnemyActor;

	UPROPERTY(EditAnywhere, Category = "Combat")
	float BaseDamage = 20.f;
	
	// Called when the combat state changes
	UPROPERTY(BlueprintAssignable, Category = "Combat")
	FOnCombatStateChanged OnCombatStateChanged;

	// Player initiates combat with specific ability
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void attackRequest(FName AbilityRowName);

	// Event triggered when the combat state changes
	UFUNCTION(BlueprintPure, Category = "Combat")
	ECombatState getState() const { return currentState; }

	// Damage dealt by the enemy to the player
	UPROPERTY(EditAnywhere, Category = "Combat")
	float enemyDamage = 15.f;

	// Delay before the enemy attacks
	UPROPERTY(EditAnywhere, Category = "Combat")
	float EnemyTurnDelay = 1.0f; 

	UPROPERTY(EditAnywhere, Category = "Combat")
	TObjectPtr<UDataTable> AbilityDataTable;



protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:	
	
	// Flag to ensure that the combat manager is initialized only once
	bool bInitialized = false;
	void InitializeCombat();
	float CurrentAbilityDamageMultiplier = 1.0f;

	// Sets the current combat state and broadcasts the state change event
	void setState(ECombatState NewState);

	// Handles the resolution of the timing window and transitions to the next combat state
	UFUNCTION()
	void HandleTimingResolved(ETimingState NewState);

	// Current state of the combat
	ECombatState currentState = ECombatState::StartBattle;

	// Timing component to manage the timing window for player input
	UPROPERTY()
	TObjectPtr<UTimingComponent> TimingComponent;

	// Health components for the player and enemy actors
	UPROPERTY()
	TObjectPtr<UHealthComponent> PlayerHealthComponent;
	UPROPERTY()
	TObjectPtr<UHealthComponent> EnemyHealthComponent;

	// Timer handle for managing the delay before the enemy attacks
	FTimerHandle EnemyTurnTimerHandle;

	// Called automatically after EnemyTurnDelay finishes
	void ExecuteEnemyTurn();

	// Bound to the player's health component's OnDeath event to handle player death
	UFUNCTION()
	void HandlePlayerDeath();
	
	// Bound to the enemy's health component's OnDeath event to handle enemy death
	UFUNCTION()
	void HandleEnemyDeath();
};
