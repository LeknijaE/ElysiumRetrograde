# Elysium Retrograde

Unreal Engine 5.8 C++ & Blueprint prototype of a turn-based combat system for **Elysium Retrograde**: a story-driven RPG built around my own original characters. Combat combines classic turn-based structure with active timing inputs, driven by reusable, designer-tunable C++ components.

> **Demo video:** _(link here)_

---

## Design Philosophy & Scope
* **Generic, tunable systems**: `TimingComponent` is decoupled from specific animations or characters, so the same component can drive *FFX*-style bars and *Clair Obscur*-style active strike inputs. Window lengths, perfect and good tolerances, and multipliers are exposed with `UPROPERTY(EditAnywhere)` for live iteration without recompiling.
* **Data-driven abilities**: Abilities live in a DataTable (`DT_Abilities`) assigned on `ACombatManager`. Quick Strike and Heavy Strike differ only in their rows (damage multiplier, timing window), so designers can author and balance new moves without touching C++.
* **Strict scope guard**: One playable character (**Etherica**) versus one enemy, finished end to end (win and lose states) before adding custom models or party members.

---

## Phase Summary
*Current build: branch `version.0.03`*

| Phase | Focus | What it delivers |
| :--- | :--- | :--- |
| **1. Timing & Health Foundations** | Core reusable components | Generic `TimingComponent` (Miss / Good / Perfect with tunable tolerances), `WBP_TimingBar` UI, and `HealthComponent` with delegates |
| **2. Combat Loop** | 1v1 turn structure | `ACombatManager` state machine (player input → timing execution → enemy turn → Victory / Defeat) with enemy response and win/lose states |
| **3. Data-Driven Abilities** | Designer-facing content | Quick Strike (**Q**) and Heavy Strike (**E**) defined in `DT_Abilities`, with distinct timing windows and damage multipliers, plus `WBP_CombatHUD` health bars and state display |
| **4. Polish & Documentation** | Tuning and write-up | Tuning log, technical design document, and 60-90 s gameplay video *(in progress)* |

---

## Project Architecture

### C++ Gameplay Framework (`Source/ElysiumRetrograde/`)
* **`ACombatManager`**: Owns the combat state machine (`ECombatState`: StartBattle, PlayerInput, TimingExecution, EnemyTurn, Victory, Defeat). Broadcasts `OnCombatStateChanged`, subscribes to `OnTimingResolved`, and applies `BaseDamage × TimingMultiplier` to the enemy. Ignores input outside the PlayerInput state. Reads ability rows from the `DT_Abilities` DataTable assigned in its Details panel.
* **`TimingComponent`**: Generic `UActorComponent` that opens a timing window, evaluates input accuracy against tunable tolerances, broadcasts `OnTimingResolved` / `OnTimingStarted`, and returns rating multipliers (`GetDamageMultiplier`).
* **`HealthComponent`**: Reusable `UActorComponent` managing current / max health, clamping at 0, and `BlueprintAssignable` delegates (`FOnHealthChanged`, `FOnDeath`).

### Blueprints & UI (`Content/`)
* **`BP_ThirdPersonCharacter`**: Etherica. Owns the Timing and Health components, routes input to the combat manager, and creates the HUD.
* **`WBP_TimingBar`**: Reads progress from `TimingComponent`, positions the Good and Perfect zones from tolerance data, and shows the rating.
* **`WBP_CombatHUD`**: Health bars for both sides plus Victory / Defeat display, bound to health and combat-state delegates.
* **`DT_Abilities`**: DataTable holding ability definitions.
* **`BP_EnemyDummy`**: Enemy with a `HealthComponent`.

### Engineering note: initialization timing
In Play-In-Editor the player pawn is spawned after the manager's `BeginPlay`, so a one-shot setup would silently fail. `ACombatManager` defers setup to `InitializeCombat()` (next-tick timer, with a retry when the first input arrives), guarded by a `bInitialized` flag.

---

## Controls

| Input | Action |
| :--- | :--- |
| **`W` `A` `S` `D`** | Move character |
| **`Q`** | Quick Strike (opens the timing window) |
| **`E`** | Heavy Strike (opens the timing window) |
| **`Space`** | Lock in your timing input |

---

## Tech Stack
* **Engine**: Unreal Engine 5.8
* **Languages**: C++20, Unreal Blueprints, UMG
* **IDE & Version Control**: Visual Studio 2022, Git / GitHub

---

## Roadmap
* [ ] **Phase 4**: Tuning log, technical design document, gameplay video
* [ ] **Next (designed, not built)**: FFX-style CTB turn timeline, Xenosaga-style Event Slots (`FinalDamage = Base × Timing × EventSlot`), Boost turn-stealing, additional characters (Aurelian, Eve)
