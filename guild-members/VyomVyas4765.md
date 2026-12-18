**Name**: Vyom Vyas

**Roll Number**: NA

**Favorite Book/Anime/Series/Game**: Far Cry

**College Name**: KJ Somaiya Institute of Technology

**Build report**:

**Status**: Works

**OS and version**: Windows 11 Home 26H2 (build 26300), x64

**Compiler and version**: GCC 16.2.0 (WinLibs MinGW-w64, x86_64-ucrt-posix-seh, r3), with the CMake 4.4.4 and Ninja 1.13.2 that come with WinLibs; git 2.51.1

**Problems with INSTALLATION.md** (steps that are wrong, missing or unclear, and what fixes them; write "none" if there were none):
- Step 1 says not to use the old MinGW.org compiler, but not what to do if it is already installed. On my machine `C:\MinGW\bin` (GCC 6.3) comes before the new compiler on `PATH`, so `cmake -B build -G Ninja` picked `C:/MinGW/bin/gcc.exe` without any warning. Configuring worked, and then `cmake --build build` failed in raylib with `win32_clipboard.h:58: fatal error: minwindef.h: No such file or directory` and `winuser.h: error: conflicting types for 'CloseWindow'`. Fix: put the new compiler's `bin` folder first on `PATH` for the session, delete `build/`, and configure again. The guide could say to run `gcc --version` before step 2 and check that it is not 6.x.
- Step 1 lists only Visual Studio and MSYS2 for Windows. WinLibs (`winget install BrechtSanders.WinLibs.POSIX.UCRT`) also works with the MinGW commands from steps 2 and 3, and it includes CMake and Ninja, so it could be listed as a third option.

Results, with the WinLibs `bin` folder first on `PATH`, from the project folder:
- `cmake -B build -G Ninja`: done in 72 s (raylib 5.5 and nlohmann/json 3.11.3 fetched).
- `cmake --build build`: 50/50 steps, no errors.
- `.\build\the_last_hand.exe`: the map window opened (level 1/3, wave 1/5, lives 12).
- `.\build\the_last_hand.exe --validate`: `OK: 3 levels, 1 runs, 8 enemies, 3 towers, 3 damage types, 12 wave cards, 4 level-end cards, 3 wave sets valid`.
- `ctest --test-dir build --output-on-failure`: 1/1 tests passed (`data_valid`).
