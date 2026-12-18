# THE HOUSE OF THE DEAD 2 - RECOMP

A static recompilation of **The House of the Dead 2** (Sega NAOMI, 1998) for Windows and Linux.
Made by **Pocket_lucho** with Claude. [Leer en español](README.es.md)

The game's SH-4 machine code is translated ahead of time into C++ (one function per basic block)
and compiled to native code. The rest of the NAOMI hardware (PowerVR2 graphics, AICA sound,
JVS input with light guns, cartridge) is emulated by the project's own runtime, the common base of the NAOMI
recompilations ([DC-PC-Base-comun](https://github.com/PocketLucho/DC-PC-Base-comun), the `base/` submodule),
shared with [Virtua NBA - Recomp](https://github.com/PocketLucho/Virtua-NBA---Recompilation). The project started
from [Flycast](https://github.com/flyinghead/flycast).

If you want to support me: https://buymeacoffee.com/pocket_lucho

## What you need

* Your own **The House of the Dead 2** romset (`hotd2.zip`, MAME naming, program ROM `epr-21585`).
* The game's own **BIOS** (`epr-21329/21330/21331.ic27`): either inside a non-merged `hotd2.zip` or as a
  separate `hod2bios.zip`. This game does **not** use the regular `naomi.zip`. The BIOS is only needed the
  first time each region is used, to create a boot snapshot; after that the game boots without it.
* Windows 10/11 x64, or Linux x86_64 (glibc 2.35+: SteamOS 3, Ubuntu 22.04 or newer, Fedora, Arch...).

**No game code, graphics, sound or BIOS is included in this repository or in the releases.**
The recompiled code is generated on your PC from your own ROM (see below).

## Getting started (Windows)

1. Download the release zip and extract it.
2. Copy `hotd2.zip` (and `hod2bios.zip` if your romset does not include the BIOS files) to `roms\`.
3. Run **`BUILD_GAME.bat`** (once). It
   * downloads the free [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) compiler (180 MB, first time only,
     checked by SHA-256),
   * runs the game up to its entry point and decodes its whole program into C++ (~78,000 blocks, a few seconds),
   * compiles it into `hotd2_game.dll` (3–15 minutes depending on the CPU),
   * deletes the generated sources.
4. Run **`HouseOfTheDead2-Recompiled.exe`**.

## Controls

| | |
|---|---|
| Mouse | aim (player 1 light gun, red crosshair) |
| Left button | fire |
| Right button | reload |
| Middle button / Enter | START |
| 5 | insert coin (only when Free Play is disabled) |
| F2 | Test button (the game's test menu: difficulty, lives, gun) |
| Tab | menu (Resume, Reset, Settings, Cheats, Exit) |
| F11 | full screen |
| Gamepad | either stick aims, A / R2 fire, B / L2 reload, Start = START, Guide or Back+Start = menu |

Keys and buttons can be changed in Settings → Controls. Player 2 aims with a second gamepad, or with the first one when "Gun 2 on the first gamepad" is on
(player 1 keeps the mouse); blue crosshair.

## Features

* Native performance (recompiled code, no JIT), cycle-exact fallback for anything not precompiled.
* BIOS-free boot from a snapshot, one per BIOS region (Japan, USA, Export), with a region selector.
* **Free Play** by default (Settings → Options).
* **Blood colour** selector (Settings → Options; the cabinet's BLOOD COLOR game setting: red or green).
* **Native 16:9**: the game camera renders the real wide view while the HUD keeps its 4:3 proportions;
  the light gun aims over the whole wide picture.
* The light gun range is widened so the shot lands exactly under the mouse crosshair, up to the screen edges.
* OpenGL 4.3 or Vulkan 1.3, FXAA antialiasing on top of supersampling (internal resolution), smooth 2D, FPS counter.
* Built-in cheats: infinite life (per player), infinite ammo (no reload).
* Own launcher and menus in Spanish and English, button remapping, save states.
* Built-in updater (Settings → System → Updates).

Not possible: ray tracing. The game does not hand a 3D scene to the hardware; it sends triangles that are
already projected and lit to the PowerVR2, so there is no scene geometry, material or light information
to trace against.

## Getting started (Linux x86_64 / SteamOS)

Download `HouseOfTheDead2-Recomp-linux-x64.tar.gz`, extract it, copy the ROM as above, then run
`./build_game.sh` once and play with `./HouseOfTheDead2.sh`. Nothing needs to be installed: if there is no C++
compiler (SteamOS), the builder downloads a portable one (Zig) into its own folder. On SteamOS do this in
Desktop Mode, then add `HouseOfTheDead2.sh` to Steam as a non-Steam game. See `README-linux.txt` in the package.

With a gamepad (Steam Deck in Game Mode) the left stick aims the gun, A or R2 fire and B or L2 reload.
Steam Input's trackpad or gyro "as mouse" also works and is more precise.

## Releases

Pushing a tag `v*` runs `.github/workflows/release.yml`, which builds both packages
(`base/tools/package_windows.sh hotd2`, `base/tools/package_linux.sh hotd2`) and publishes them as a GitHub release.
The updater looks for `HouseOfTheDead2-Recomp-win64.zip` / `HouseOfTheDead2-Recomp-linux-x64.tar.gz`: keep these names.

## Building from source

```bash
git clone --recursive https://github.com/PocketLucho/House-of-the-Dead-2---recomp
cd House-of-the-Dead-2---recomp
# Windows package (program + builder), cross-compiled from Linux:
LLVM_MINGW=/path/to/llvm-mingw-20251104-ucrt-ubuntu-22.04-x86_64 base/tools/package_windows.sh hotd2 dist
# Linux package (see the script header for the apt dependencies):
base/tools/package_linux.sh hotd2 dist
# just the program, for development:
cmake -S base/program -B build -G Ninja -DNAOMI_GAME_DIR=$PWD/hotd2 -DCMAKE_BUILD_TYPE=Release && ninja -C build
```

Layout: `base/` is the common base (submodule, see its README); `hotd2/` is what is this game's own: `game.env`
(names), `game/game.cpp` (the game's profile: ROM sets, its BIOS, entry point, light guns, cheats, options,
widescreen and gun range patches), `seeds.txt`, `res/` (icon), `docs/`.

Technical documentation: [hotd2/docs/TECHNICAL.md](hotd2/docs/TECHNICAL.md). Development notes:
[hotd2/docs/STATUS.md](hotd2/docs/STATUS.md).

## Legal

* This project is licensed under the **GNU GPL v2** (inherited from Flycast, see `LICENSE`).
  Flycast's original README is kept in the base (`base/README.flycast.md`).
* It contains **no copyrighted material from Sega**: no ROM, BIOS, graphics, sounds, music or translated
  game code. Graphics, sound and music are always read at run time from the user's own ROM, so nothing
  has to be extracted or converted; the recompiled code (`hotd2_game.dll`) and the boot snapshots
  (`data/hotd2_boot_*.state`, which contain the BIOS and the game's memory) are generated locally from the
  user's files and **must not be redistributed**.
* `hotd2/seeds.txt` only lists addresses of code entry points, used to guide the decoder.
* The program icon is an original drawing; the game's logo is not used.
* "The House of the Dead", "SEGA" and "NAOMI" are trademarks of their owners; they are used only to describe
  what this software is compatible with. This project is not affiliated with or endorsed by them.
* This is not legal advice. Dumping your own cartridge is the only way to obtain the ROM legitimately.
