# Malacca Kingdom CRPG (Prototype)

A turn-based isometric tactical RPG prototype set in the Malacca Sultanate, built from scratch in **C++20** with **raylib**. Explore a grid map, talk to NPCs through branching dialogue, and fight pirates in tile-based combat.

<!-- TODO: add a 5-10 second GIF here (exploration -> dialogue -> a fight). Example:
![Gameplay](docs/gameplay.gif)
-->

## Features

- **Isometric grid map** with obstacles, tile occupancy, and smooth interpolated movement
- **Turn-based combat** driven by a state machine (round start, player turn, AI turn, round end) with initiative order based on a stat
- **Movement range highlighting** using breadth-first search (BFS), so reachable tiles respect obstacles and other units
- **Multiple enemies** with simple chase-and-attack AI
- **Faction system** (player, enemy, neutral) used for targeting, turn order, and win/lose checks
- **Branching dialogue** with choices that can end a conversation or start a fight
- **Scene flow** between exploration, dialogue, combat, and game over, with restart

## Technical highlights

- **Entity-Component-System (ECS).** Entities are plain IDs, components are plain data structs (position, health, combat stats, weapon, movement), and a `Registry` stores each component type in its own map. Gameplay logic lives in free-function "systems", which keeps data and behavior separate and makes it easy to add new kinds of units.
- **BFS for movement range.** `ComputeReachable` returns a distance grid used both to validate a move and to draw the green movement tiles, so the rules and the visuals can't disagree.
- **Faction enum instead of string checks.** Early versions compared archetype strings like `"Pendekar"`. Replacing them with an `enum class Faction` removed a class of silent typo bugs and made queries like "all living enemies" a single registry call.
- **Header/source separation.** Declarations live in `.hpp` files and definitions in `.cpp` files to keep builds fast and avoid duplicate-definition linker errors.
- **Defensive component access.** Registry getters return `nullptr` for missing components, and systems check before use, so a malformed entity is skipped instead of crashing.

## Controls

| Context | Input | Action |
|---|---|---|
| Exploration | Hold left mouse button | Move toward the hovered tile |
| Exploration | Walk near an enemy, or press `Space` | Start combat |
| Exploration | `Z` (next to an NPC) | Start dialogue |
| Dialogue | Left click an option | Choose a reply |
| Combat | Left click a tile | Move (limited by movement points) |
| Combat | `ATTACK` button, then click an enemy | Attack if in weapon range |
| Combat | `END TURN` button or `Space` | End your turn |
| Game over | `R` | Restart |

## Building

**Requirements:** Windows, Visual Studio 2022 (Desktop development with C++ workload), and raylib.

1. Clone the repository.
2. Open `YourProject.sln` in Visual Studio.
3. _[How raylib is provided: see below]_
4. Check **Project > Properties > C/C++ > Language > C++ Language Standard** is set to **ISO C++20**.
5. Select the **x64** platform and a **Debug** or **Release** configuration, then press **F5**.

**Requirements:** a C++20 compiler and [raylib](https://www.raylib.com/).

**Steps:** _[fill in for Visual Studio / CMake]_

## Project structure

| File | Purpose |
|---|---|
| `Components.hpp` | Component structs and enums (factions, scenes, combat states, dialogue data) |
| `EcsEngine.hpp / .cpp` | The `Registry`: entity creation and component storage and queries |
| `GridMap.hpp` | Tile grid with obstacles and occupancy |
| `Systems.hpp / .cpp` | Isometric math and drawing, BFS, movement, damage, and the combat state machine |
| `main.cpp` | Window setup, entity setup, scene loop, input, and rendering |

## Roadmap

- Load dialogue and unit data from JSON instead of hardcoding it
- NPCs that can turn hostile mid-conversation
- Larger map with multiple encounters
- Move more logic out of `main.cpp` into dedicated modules

## Credits

<!-- TODO: list every asset you did not make, with author, source link, and license. -->

_No third-party assets yet._

## License

<!-- TODO: choose a license (for example MIT) and add a LICENSE file, or remove this section. -->
