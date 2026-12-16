**Name**: Pranjal Gupta

**Roll Number**: NA

**Favorite Book/Anime/Series/Game**: The art of not giving a Fuck

**College Name**: MNNIT

**Build report**:

**Status**: Works

**OS and version**: Windows (NT 10.0.26300.0, 26H2, Build 26300.9974, x64)

**Compiler and version**: g++.exe (Rev3, Built by MSYS2 project) 13.2.0 (MinGW-w64 UCRT64); CMake 4.1.1-msvc1

**Problems with INSTALLATION.md** (steps that are wrong, missing or unclear, and what fixes them; write "none" if there were none):

- On Windows with Visual Studio Build Tools installed, `cmake` is not on the default PowerShell `PATH` unless using Developer PowerShell or invoking CMake by its full path.
- An older `C:\MinGW\bin\g++.exe` on `PATH` failed with `Illegal System DLL Relocation`, and the default Visual Studio 18 MSBuild generator hit `MSB4062` (`0x800705AF`) in the automated environment. Prepending `C:\msys64\ucrt64\bin` to `PATH` and configuring with `-G "MinGW Makefiles" -DCMAKE_C_COMPILER=C:/msys64/ucrt64/bin/gcc.exe -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe` resolved this and built cleanly.
- Running `.\build\the_last_hand.exe --validate` or `ctest` from a plain PowerShell without `C:\msys64\ucrt64\bin` first on `PATH` failed with exit code `0xc0000139` because `C:\MinGW\bin\libstdc++-6.dll` shadowed `C:\msys64\ucrt64\bin\libstdc++-6.dll`. Running `$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH` in the shell (or using the MSYS2 UCRT64 shell as `INSTALLATION.md` mentions) fixed it.

**Commands and results** (from project root, commit `88f0708`):

```text
cmake -B build -G "MinGW Makefiles" -DCMAKE_C_COMPILER=C:/msys64/ucrt64/bin/gcc.exe -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe
  Configured raylib v5.5 and nlohmann_json v3.11.3 cleanly.
cmake --build build --parallel 4
  Built tlh_core, the_last_hand.exe, and enemy_test.exe with exit code 0.
.\build\the_last_hand.exe --validate
  OK: 3 levels, 1 runs, 8 enemies, 3 towers, 3 damage types, 12 wave cards, 4 level-end cards, 3 wave sets valid
ctest --test-dir build --output-on-failure
  2/2 tests passed (data_valid, enemy_test).
.\build\the_last_hand.exe
  Initialized raylib 5.5 (960 x 540, OpenGL 3.3.0 on Intel(R) UHD Graphics) and stayed running cleanly.
```
