# TankCity3D

Restoring my 1999 source code for a Direct3D-based tank game.

The codebase has been minimally adapted to build in Visual Studio 2022. Unfortunately, the original game assets (textures, sounds, and meshes) have been lost.

I used an AI assistant to generate a few basic placeholder assets from the geometry coordinates-they look rough, but they allow the game to render.

## Prerequisites

This project was originally created in Visual C++ 6.0 and targeted Windows 9x and DirectX 7. I made minimal updates to compile it in Visual Studio 2022 Community and run it on Windows 10 and 11. However, the DirectX 7 dependency remains, so you will need the legacy Microsoft DirectX SDK (June 2010) (along with DirectX 7 SDK headers/libraries) installed to build it.

## Level Design

Levels are stored in `data1.txt`. This file must be plain ANSI text because the parser reads characters byte-by-byte. Line endings must use two characters - CR+LF (`\r\n`) - as the parser strictly skips two bytes to advance to the next line. Each map is a 44x44 grid of cells.

The file structure is as follows (see the included `data1.txt` for a working example):

1. **Level Header:** The first 4 bytes are ignored (typically a 2-digit level number like `01` followed by CR+LF).
2. **Surface Texture Index:** 1 digit selecting the ground texture (`surf1.bmp`, `surf2.bmp`, etc.).
3. **Player Base X Coordinate:** 2 digits.
4. **Player Base Y Coordinate:** 2 digits.
5. **Enemy Base Active Flags:** 10 lines of single-digit flags (`1` or `0`) enabling or disabling each of the 10 possible enemy bases.
6. **Enemy Base Coordinates:** 20 lines defining the coordinates of the 10 enemy bases (alternating X and Y lines, 2 digits each).
7. **Enemy Base Tiers:** 10 lines of single digits (`0`-`2`) specifying each base's tier; higher numbers spawn more powerful tanks.
8. **Enemy Spawn Intervals:** 10 lines of 6-digit values specifying each base's spawn interval in milliseconds.
9. **Power-Up Flags:** 4 lines of `1` or `0` flags enabling or disabling specific power-up spawns:
   * Line 1: **Star** (upgrades the player's tank)
   * Line 2: **Grenade** (destroys all enemies on the map)
   * Line 3: **Clock** (temporarily freezes all enemies)
   * Line 4: **L** (advances to the next level)
10. **Map Grid:** 44 rows of 44 digits each defining the terrain layout:
    * `0` - Empty cell
    * `1` - Steel block (indestructible by standard projectiles)
    * `2` - Water (impassable)
    * `3` - Trees (conceals tanks underneath)
    * `4` - Concrete block
    * `5` - Brick building (destroyable with a single shot)
