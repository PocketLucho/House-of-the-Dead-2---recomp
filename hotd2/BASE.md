# The House of the Dead 2 on the common NAOMI base (in progress)

This folder is the game's part for the common NAOMI recompilation base (the project's own runtime,
without Flycast), the same structure as Virtua NBA - Recomp:

* `game.env` — names shared by the program, the builder and the release packages
* `game/game.cpp` — the game's profile: ROM sets, its own BIOS (hod2bios), entry point and program
  area (no NAOMI ROM header), light guns, cheats, options (free play, blood color), widescreen
* `seeds.txt` — code entry points for the generator; `res/` — icon

Until the base has its own repository it lives in Virtua NBA - Recomp (`base/`). Build with:

```bash
cmake -S <Virtua NBA repo>/base/program -B build -DNAOMI_GAME_DIR=$PWD/hotd2 -DCMAKE_BUILD_TYPE=Release
LLVM_MINGW=... <Virtua NBA repo>/base/tools/package_windows.sh hotd2 dist
```

Not tested with the ROM yet. The current release is still the Flycast-based program in the rest of
this repository.
