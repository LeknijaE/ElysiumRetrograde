# Elysium Retrograde

Unreal Engine 5.8 C++ & Blueprint gameplay prototype featuring a generic, data-driven `TimingComponent`, `HealthComponent` delegates, and tunable turn-based combat mechanics for **Elysium Retrograde**.

---

## Design Philosophy & Scope
* **Generic, Tunable Systems**: `TimingComponent` is decoupled from specific animations or characters so the same component can drive *FFX*-style overdrive bars and *Clair Obscur*-style active strike inputs. Window lengths, perfect zones, and rating thresholds are exposed via `UPROPERTY(EditAnywhere)` for live iteration without recompiling.
* **Data-Driven Architecture**: Abilities and combat tuning parameters are designed to live in `UDataAsset` / `DataTable` structures so designers can author and balance new moves without touching C++.
* **Strict Scope Guard**: Focused on a tight, single-character prototype (**Etherica** vs. one enemy) through Phases 1–3 before introducing custom character models or additional party members.

---

## Current Progress (`version0.02`)
* **Phase 1 (Complete - `version.0`)**: Generic C++ `TimingComponent` (`Miss` / `Good` / `Perfect` evaluation with editor-tunable thresholds), dynamic UMG timing bar (`WBP_TimingBar`), C++ `HealthComponent` (`FOnHealthChanged` / `FOnDeath` delegates), and initial damage loop against `BP_EnemyDummy`.
* **Phase 2 (Complete - `version0.02`)**: C++ `ACombatManager` 1v1 state machine (`PlayerInput` → `TimingExecution` → `EnemyTurn` → `Victory` / `Defeat`), delayed enemy counterattack timer, `OnDeath` victory/defeat resolution, and `WBP_CombatHUD` displaying live health bars and combat phase text.
* **Phase 3 (Up Next - `version0.03`)**: Data-driven abilities (`Quick Strike` vs. `Heavy Strike`) configured via a `DataTable` / `UDataAsset` with distinct damage multipliers and `TimingWindowLength` values.

---

## Project Architecture

### C++ Gameplay Framework (`Source/ElysiumRetrograde/`)
* **`CombatManager` (`.h` / `.cpp`)**: Orchestrates the 1v1 combat state machine (`ECombatState`), broadcasts `OnCombatStateChanged`, resolves timing-scaled player attacks against the enemy's `HealthComponent`, runs a delayed `EnemyTurn` counterattack timer, and binds `OnDeath` delegates for `Victory` / `Defeat` transitions.
* **`TimingComponent` (`.h` / `.cpp`)**: Generic `UActorComponent` that opens a timing window, tracks normalized input accuracy against editor-tunable thresholds (`EditAnywhere`), broadcasts `OnTimingResolved`, and returns rating multipliers (`GetDamageMultiplier`).
* **`HealthComponent` (`.h` / `.cpp`)**: Reusable `UActorComponent` managing `CurrentHealth`, `MaxHealth`, clamping at `0`, and `BlueprintAssignable` delegates (`FOnHealthChanged`, `FOnDeath`).

### Blueprints & UI (`Content/`)
* **`BP_ThirdPersonCharacter`**: Equipped with `HealthComponent` and `TimingComponent`; spawns `WBP_TimingBar` and `WBP_CombatHUD` on `BeginPlay` and routes player inputs (`Q` and `Space`) to `CombatManager` and `TimingComponent`.
* **`WBP_CombatHUD`**: UMG widget displaying live player and enemy health bars bound to `OnHealthChanged` alongside real-time combat state text (`Text_CombatPhase`) bound to `OnCombatStateChanged`.
* **`WBP_TimingBar`**: UMG widget bound to `TimingComponent` that dynamically positions the Good and Perfect hit zones (`PositionZone`) and displays live strike ratings.
* **`BP_EnemyDummy`**: Target dummy actor equipped with `HealthComponent` for verifying real-time health depletion and defeat resolution.

---

## Controls (Current Prototype)

| Input | Action |
| :--- | :--- |
| **`W` `A` `S` `D`** | Move character |
| **`Q`** | Initiate attack (`attackRequest`) during `PlayerInput` |
| **`Space`** | Submit timing input during `TimingExecution` |

---

## Tech Stack
* **Engine**: Unreal Engine 5.8
* **Languages**: C++20, Unreal Blueprints, UMG
* **IDE & Version Control**: Visual Studio 2022, Git / GitHub

---

## Roadmap
* [x] **Phase 1 (`version.0`)**: Generic `TimingComponent` with `EditAnywhere` tuning thresholds, `WBP_TimingBar` UI, `HealthComponent`, and dummy damage verification
* [x] **Phase 2 (`version0.02`)**: 1v1 turn-based combat state machine (`ACombatManager`), enemy counterattack loop, and `WBP_CombatHUD`
* [ ] **Phase 3 (`version0.03`)**: Data-driven abilities (`Quick Strike` vs. `Heavy Strike`) via `DataTable` / `UDataAsset` (damage multiplier, timing window length)
* [ ] **Phase 4**: Technical design write-up (rationale, tuning iterations, designed *Xenosaga*/*FFX* turn timeline & Boost systems) & 60–90s gameplay showcase video
