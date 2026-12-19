THE HOUSE OF THE DEAD 2 - RECOMP  (Made by Pocket_lucho with Claude)
====================================================================

Static recompilation of The House of the Dead 2 (Sega NAOMI, 1998).
If you want to support me: https://buymeacoffee.com/pocket_lucho

SETUP
1. Copy your hotd2.zip romset to the "roms" folder. The game has its own BIOS
   (epr-21329/21330/21331.ic27, NOT naomi.zip): if your hotd2.zip does not include
   those files, copy hod2bios.zip to "roms" too. It is only needed the first time.
2. Run BUILD_GAME.bat ONCE. It downloads the free llvm-mingw compiler (180 MB, first time
   only), generates the game code from YOUR ROM and compiles it into hotd2_game.dll
   (3 to 15 minutes).
3. Run HouseOfTheDead2-Recompiled.exe.

This package contains nothing from the game: no ROM, BIOS, graphics, sound or code.
hotd2_game.dll and data\hotd2_boot_*.state are generated from your files: do not share them.

CONTROLS (player 1 = mouse as light gun)
  Mouse                  aim (red crosshair)
  Left button            fire
  Right button           reload
  Middle button / Enter  START
  5                      insert coin (only if Free Play is disabled)
  F2                     Test button: the game's test menu (difficulty, lives, gun)
  Tab                    menu: Resume, Reset, Settings, Cheats, Exit
  Alt+Enter              full screen
  Gamepad                either stick aims, A / R2 fire, B / L2 reload, Start = START,
                         Guide or Back+Start = menu
Keys and buttons: Settings -> Controls. Player 2: a second gamepad (or the first one, with Settings -> Controls -> "Gun 2 on the first
gamepad"; player 1 keeps the mouse). Blue crosshair; Start and Back are its START and coin.

OPTIONS (Tab key)
- Options: Free Play (on by default), Blood color.
- Video: OpenGL, Vulkan or DirectX 11 graphics (Windows; usually faster on Intel), 16:9 widescreen (real 16:9 camera, 4:3 HUD, the gun aims
  over the whole picture), FXAA antialiasing, internal resolution, smooth 2D, FPS,
  "Accurate transparency" (turn it off on slow GPUs such as Intel: much lighter).
- Native depth interpolation is on (avoids the floor glitches on Intel GPUs).
- Slow computers: the first time you play the speed is measured; below 45 FPS accurate
  transparency is turned off and the resolution drops to 1.5x (1x if still slow). A notice is
  shown; change it in Settings > Video.
- System: region (Japan, USA, Export), language, updates.
- Cheats (paused): infinite life (player 1 / player 2), infinite ammo.

UPDATES: Settings > System > Updates looks for a new version on GitHub, downloads and installs
it (settings and the built game are kept). If the new version improves the game code, the menu
suggests Settings > System > Build the game code again.

TROUBLESHOOTING
- "Game code module not found": run BUILD_GAME.bat.
- If the menu says the game code can be improved: Settings > System > Build the game code again.
- Boot problems: delete data\hotd2_boot_*.state (recreated with the BIOS files).

GPL v2 license (it started from Flycast; it now uses the project's own base, DC-PC-Base-comun). Source code:
https://github.com/PocketLucho/House-of-the-Dead-2---recomp
