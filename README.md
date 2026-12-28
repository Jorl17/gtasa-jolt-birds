# Jolt Birds

Lets the birds of [Project Birds](https://www.patreon.com/c/MrRealistic) fly when [Jolt Physics SA](https://www.patreon.com/MrRealistic/posts/gta-trilogy-jolt-173433395) is installed too. Without this add-on, the birds fall dead from the sky after about a second.

This is one part of [my custom GTA San Andreas mod set](https://github.com/Jorl17/gtasa-mods), the way in which I play the game.

## What you need

- GTA San Andreas **1.0 US** (`gta_sa.exe`). If you have the Steam or the Rockstar version, downgrade it to 1.0 US first.
- [Mod Loader](https://github.com/thelink2012/modloader) and an [ASI loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader).
- [Jolt Physics SA](https://www.patreon.com/MrRealistic/posts/gta-trilogy-jolt-173433395), the build of 26 October 2026.
- [Project Birds](https://www.patreon.com/c/MrRealistic).
- [llvm-mingw](https://github.com/mstorsjo/llvm-mingw), to build the add-on. There is no finished file to download yet.

## Install

1. Install everything under "What you need".
2. Download this repository and build the add-on, see [Build and tests](#build-and-tests). You get the file `AppRecipes.JoltBirds.asi`.
3. Close the game. Make a new folder in `modloader`, for example `modloader/Jolt Birds`, and copy `AppRecipes.JoltBirds.asi` into it.
4. Start the game and load a save. Then open `AppRecipes.JoltBirds.log`, which is in the same folder. The line `1.0.0 on.` means that the add-on works.

To remove the add-on, delete that folder.

I normally install my whole game with [App Recipes](https://github.com/Jorl17/app-recipes), my personal installer. You do not need it here.

## How it works

**The problem.** For the game, the birds are people. The script of [Project Birds](https://www.patreon.com/c/MrRealistic) puts each bird at its place in the air in every frame, and this clears the flag for standing on something. In [Jolt Physics](https://www.patreon.com/MrRealistic/posts/gta-trilogy-jolt-173433395), a person who has been off the ground for a second, with nothing in the 3 m below, falls from a height and becomes a ragdoll. The birds have only 1 health, so they die.

**The fix.** [Jolt Physics](https://www.patreon.com/MrRealistic/posts/gta-trilogy-jolt-173433395) checks every person once per frame and leaves out people with a parachute. We make it leave out living birds too. A bird that was shot still falls as a ragdoll.

We recognise the birds by the numbers of their models, 15334 to 15337 and 17977, as they are in `Project Birds/loader.txt`. We change [Jolt Physics](https://www.patreon.com/MrRealistic/posts/gta-trilogy-jolt-173433395) only in memory, and only in the build that is listed above. In the log, there is a line for each bird that died, up to 40, with the cause.

### Addresses in gta_sa.exe 1.0 US

We read, call or change these addresses:

| Address | Name in the source | What it is |
|---|---|---|
| `0x53E981` | `GAME_PROCESS_CALL` | in Idle: call CGame::Process |

### Offsets in JoltPhysics.SA.asi of 26 October 2026

The offsets count from the start of the loaded file:

| Address | Name in the source | What it is |
|---|---|---|
| `0x201EE0` | `SKIP_FUNCTION` | the function that it calls |
| `0x27A513` | `SKIP_CALL` | in the check of one person: the call that finds out whether to leave them out |

## Build and tests

Put the `bin` folder of [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) in `PATH` and run this in a shell such as [Git Bash](https://git-scm.com/downloads):

    sh build.sh

The test runs the check from your own `JoltPhysics.SA.asi` on a bird in the air and on a person:

    test_jolt_birds.exe <JoltPhysics.SA.asi>

## Licence

GNU General Public License, version 3, see [LICENSE](LICENSE). GTA San Andreas belongs to Rockstar Games, and the other mods belong to their authors. This project has no connection to them.
