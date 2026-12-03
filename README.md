# Dungeon Quest 64

An original Nintendo 64 dungeon crawler inspired by classic first-person,
grid-based dungeon adventures.

## Current prototype

This is the first source-code milestone. It provides:

- A basic dungeon map
- A party/player position
- Grid movement and turning using controller port 1
- A simple status message and attack placeholder
- A 320x240 N64 display loop

**This is not yet the finished 3D game.** The first prototype uses a simple
map view so we can confirm the N64 build and controller loop before adding
the first-person renderer, monsters, inventory, combat and multiplayer.

## Planned features

- One shared first-person view for the whole party
- Up to four local players using the four N64 controller ports
- Independent character actions, health and equipment
- Drop-in/drop-out party members
- Warriors, knights, wizards and priests
- Monsters, doors, keys, treasure, traps and multiple dungeon levels

## Files

- `dungeonquest.code.c` - current C source file
- `README.md` - project notes and setup information

## Building

The game is intended to be built with the
[libdragon Nintendo 64 SDK](https://github.com/DragonMinded/libdragon).

The source file uses libdragon's display and controller APIs. A build
configuration (Makefile and automated GitHub Actions workflow) still needs
to be added before GitHub can produce a `.z64` ROM.

Once the build configuration is added, the output ROM will be named
`dungeonquest.z64`.

## Controls in this prototype

Use controller port 1:

| Button | Action |
| --- | --- |
| D-pad Up | Move forward |
| D-pad Down | Move backward |
| D-pad Left | Turn left |
| D-pad Right | Turn right |
| A | Attack placeholder |
| Start | Return to entrance |

## Multiplayer status

Four-player drop-in/drop-out is part of the design, but it is **not
implemented in this first prototype**. We will add controller ports 2-4
and party-member state in a later milestone.

## Project status

Early development / prototype. Not a finished game or release ROM.
