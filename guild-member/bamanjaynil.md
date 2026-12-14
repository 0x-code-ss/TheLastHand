**Name**: Jaynil Baman

**Roll Number**: 20253074

**Favorite Book/Anime/Series/Game**: Hollow Knight

**College Name**: MNNIT Allahabad

**Build report**:

**Status**: Works

**OS and version**: Windows 11 (x86_64)

**Compiler and version**: g++.exe (Rev4, Built by MSYS2 project) 16.2.0 (CMake 3.31.5 + Ninja 1.12.1)

**Problems with INSTALLATION.md** (steps that are wrong, missing or unclear, and what fixes them; write "none" if there were none): On Windows with MSYS2 UCRT64 (`g++ 16.2.0`) when `mingw32-make` is not installed, `cmake -B build` needs `-G Ninja` (or installing `mingw-w64-ucrt-x86_64-make`). With Ninja and explicit `-DCMAKE_C_COMPILER=gcc.exe -DCMAKE_CXX_COMPILER=g++.exe`, raylib 5.5 and nlohmann_json 3.11.3 fetched and built cleanly, and `./build/the_last_hand.exe --validate` printed `OK: 3 levels, 1 runs, 8 enemies, 3 towers, 3 damage types, 12 wave cards, 4 level-end cards, 3 wave sets valid`.
