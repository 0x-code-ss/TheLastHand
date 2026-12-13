**Name**: Nikhil Gavel

**Roll Number**: 261000060

**Favorite Book/Anime/Series/Game**: The Apothecary Diaries

**College Name**: IIIT Naya Raipur

**Build report**:

**Status**: Works

**OS and version**: Windows 11 Home (10.0.26300)

**Compiler and version**: GCC 16.1.0 (MSYS2 UCRT64), CMake 4.3.3, Ninja 1.13.2

**Problems with INSTALLATION.md** (steps that are wrong, missing or unclear, and what fixes them; write "none" if there were none):
- With MSYS2/MinGW on Windows, the guide doesn't say how to install CMake. I used `pacman -S mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja` in the UCRT64 shell.
- `cmake -B build` needs a generator on MinGW. `cmake -B build -G Ninja` works.
