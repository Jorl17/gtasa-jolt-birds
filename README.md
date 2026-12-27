# Jolt Birds

The birds of [Project Birds](https://www.patreon.com/c/MrRealistic) no longer fall dead from the sky with [Jolt Physics](https://www.patreon.com/MrRealistic/posts/gta-trilogy-jolt-173433395).

An add-on for GTA San Andreas. It is part of [my custom GTA San Andreas mod set](https://github.com/Jorl17/gtasa-mods), the way in which I play the game. That repository lists all the parts.

## What you need

- GTA San Andreas **1.0 US** (`gta_sa.exe`). Other versions have other addresses, and Steam and Rockstar copies must be downgraded first.
- [Mod Loader](https://github.com/thelink2012/modloader) and an [ASI loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader).
- [Jolt Physics SA](https://www.patreon.com/MrRealistic/posts/gta-trilogy-jolt-173433395), the build of 26 October 2026.
- [Project Birds](https://www.patreon.com/c/MrRealistic).

## Install

1. Install everything under "What you need".
2. Build the add-on, see "Build". There are no ready builds here yet.
3. Close the game and put the `.asi` file into a new folder in `modloader`, for example `modloader/Jolt Birds/`.
4. Start the game. The `.log` file next to the add-on says whether it works. To remove the add-on, delete the file again.

I install my own setup with [App Recipes](https://github.com/Jorl17/app-recipes), my personal tool that puts a whole modded game together from a recipe. You do not need it for this add-on.

## How it works

AppRecipes.JoltBirds.asi 1.0.0: Jolt Physics leaves the living birds of Project Birds alone, in GTA San Andreas 1.0 US.

The birds are people for the game. The bird script keeps them in the air with SET_CHAR_COORDINATES in every frame, and that clears
the flag that says that they stand on something. In Jolt Physics, a person who has been off the ground for a second with nothing in
the 3 m below them has a high fall. So flying birds became ragdolls, fell and died, because they have 1 health.

Jolt checks everyone once per frame, and skips someone who has a parachute. We make it skip a living bird too. A bird that was shot
still becomes a ragdoll.

## Addresses

What we read, call or change in `gta_sa.exe` 1.0 US, with the names from the source:

| Address | Name | |
|---|---|---|
| `0x53E981` | `GAME_PROCESS_CALL` | in Idle: call CGame::Process |

## Build

`sh build.sh`, with the `bin` folder of [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) (i686) in `PATH`.

Tests: `test_jolt_birds.c`. The comment at the top of each one says how to run it.

## Licence

GNU General Public License, version 3, see [LICENSE](LICENSE). GTA San Andreas belongs to Rockstar Games, and the other mods to their authors. This project has no connection to them.
