# Elysium Retrograde

Unreal Engine 5.8 C++ & Blueprint gameplay prototype featuring a generic, data-driven `TimingComponent`, `HealthComponent` delegates, and tunable turn-based combat mechanics for **Elysium Retrograde**.

---

## Design Philosophy & Scope
* **Generic, Tunable Systems**: `TimingComponent` is decoupled from specific animations or characters so the same component can drive *FFX*-style overdrive bars and *Clair Obscur*-style active strike inputs. Window lengths, perfect zones, and rating thresholds are exposed via `UPROPERTY(EditAnywhere)` for live iteration without recompiling.
* **Data-Driven Architecture**: Abilities and combat tuning parameters are designed to live in `UDataAsset` / `DataTable` structures so designers can author and balance new moves without touching C++.
* **Strict Scope Guard**: Focused on a tight, single-character prototype (**Etherica** vs. one enemy) through Phases 1–3 before introducing custom character models or additional party members.

---

## Current Progress (`version.0`)
* **Phase 1 (Complete)**: Generic C++ `TimingComponent` (`Miss` / `Good` / `Perfect` evaluation with editor-tunable thresholds), dynamic UMG timing bar (`WBP_TimingBar`), C++ `HealthComponent` (`FOnHealthChanged` / `FOnDeath` delegates), and initial damage loop against `BP_EnemyDummy`.
* **Phase 2 (Up Next)**: Minimal 1v1 turn-based combat loop with turn order, player attack flow, and enemy response.

---

## Project Architecture

### C++ Gameplay Framework (`Source/ElysiumRetrograde/`)
* **`TimingComponent` (`.h` / `.cpp`)**: Generic `UActorComponent` that opens a timing window, tracks normalized input accuracy against editor-tunable thresholds (`EditAnywhere`), broadcasts `OnTimingResolved`, and returns rating multipliers (`GetDamageMultiplier`).
* **`HealthComponent` (`.h` / `.cpp`)**: Reusable `UActorComponent` managing `CurrentHealth`, `MaxHealth`, clamping at `0`, and `BlueprintAssignable` delegates (`FOnHealthChanged`, `FOnDeath`).

### Blueprints & UI (`Content/`)
* **`BP_ThirdPersonCharacter`**: Spawns `WBP_TimingBar`, locates the target actor, and routes resolved timing ratings into scaled damage (`BaseDamage × Multiplier`).
* **`WBP_TimingBar`**: UMG widget bound to `TimingComponent` that dynamically positions the Good and Perfect hit zones (`PositionZone`) and displays live strike ratings.
* **`BP_EnemyDummy`**: Target dummy actor equipped with `HealthComponent` for verifying real-time health depletion.

---

## Controls (Current Prototype)

| Input | Action |
| :--- | :--- |
| **`W` `A` `S` `D`** | Move character |
| **`Space`** | Jump |
| **`1`** | Open timing window |
| **`2`** | Resolve timing input |

---

## Tech Stack
* **Engine**: Unreal Engine 5.8
* **Languages**: C++20, Unreal Blueprints, UMG
* **IDE & Version Control**: Visual Studio 2022, Git / GitHub

---

## Roadmap
* [x] **Phase 1 (`version.0`)**: Generic `TimingComponent` with `EditAnywhere` tuning thresholds, `WBP_TimingBar` UI, `HealthComponent`, and dummy damage verification
* [ ] **Phase 2**: Minimal 1v1 turn-based combat loop (turn order state machine, Etherica attack flow, enemy turn/telegraph)
* [ ] **Phase 3**: Data-driven abilities via `UDataAsset` / `DataTable` (cost, damage multiplier, timing window length)
* [ ] **Phase 4**: Technical design write-up (rationale, tuning iterations, post-mortem) & 60–90s gameplay showcase video
