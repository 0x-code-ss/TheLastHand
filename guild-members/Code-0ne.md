**Name**: Anushka Ghosh

**Roll Number**: 197

**Favorite Book/Anime/Series/Game**: And Then There Were None

**College Name**: Institute of Engineering and Managament, Kolkata

**Build report**:

**Status**: Works

**OS and version**: Windows 11 Home Single Language 10.0.26300 (x64)

**Compiler and version**: g++.exe (MinGW-W64 x86_64-ucrt-posix-seh, built by Brecht Sanders, r3) 16.2.0; mingw32-make 4.4.1; CMake 4.4.4; git 2.54.0.windows.1

**Problems with INSTALLATION.md** (steps that are wrong, missing or unclear, and what fixes them; write "none" if there were none):
- Step 1 (Windows) says install MinGW-w64 + CMake + git but does not specify a known-good MinGW-w64 distribution or that CMake must be on PATH. CMake was missing on my machine (installed with `winget install --id Kitware.CMake -e`).
- Step 2 as written (`cmake -B build`) failed on a MinGW-only Windows setup (no Visual Studio): CMake defaulted to NMake Makefiles and errored with `'nmake' ... no such file or directory` / `CMAKE_CXX_COMPILER not set`. Fix (after deleting `build/`): `cmake -B build -G "MinGW Makefiles" -DCMAKE_MAKE_PROGRAM="<path-to-mingw32-make.exe>" -DCMAKE_C_COMPILER="<path-to-gcc.exe>" -DCMAKE_CXX_COMPILER="<path-to-g++.exe>"`. INSTALLATION.md should include explicit MinGW commands.
- First attempt used MinGW.org GCC 6.3.0 (`C:\MinGW`) and the build failed while compiling raylib 5.5 (`build/_deps/raylib-src/src/raudio.c`) due `CloseWindow`/`ShowCursor` symbol conflicts with Windows headers. Fix: use a modern MinGW-w64 toolchain (I used WinLibs `BrechtSanders.WinLibs.POSIX.UCRT`, GCC 16.2.0). INSTALLATION.md should note the required/recommended MinGW-w64 version.
- After a successful build, running `.\build\the_last_hand.exe --validate` / `ctest` failed with exit code `0xc0000135` until the MinGW-w64 `bin` folder was added to PATH for the session (runtime DLL resolution). INSTALLATION.md should mention this for MinGW builds.

Validation result (with WinLibs `bin` on PATH): `./build/the_last_hand.exe --validate` -> `OK: 3 levels, 1 runs, 8 enemies, 3 towers, 3 damage types, 12 wave cards, 4 level-end cards, 3 wave sets valid` (exit code 0). `ctest --test-dir build --output-on-failure` -> 2/2 tests passed (`data_valid`, `enemy_test`). `./build/the_last_hand.exe` launched from project root and stayed running (terminated manually after confirming it started).