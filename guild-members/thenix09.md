**Name**: Jatin

**Roll Number**: IIt2025101

**Favorite Book/Anime/Series/Game**: bleach

**College Name**: IIITA

**Build report**:

**Status**: Works

**OS and version**: Microsoft Windows (10.0.26300.9974)

**Compiler and version**: GCC 16.2.0 (MSYS2 UCRT64)

**Problems with INSTALLATION.md** (steps that are wrong, missing or unclear, and what fixes them; write "none" if there were none):

The Windows installation instructions do not specify the minimum compiler version required for C++17.

I had GCC 6.3.0 installed, so I upgraded to GCC 16.2.0 using MSYS2 UCRT64.

I configured the project using `cmake -B build -G Ninja` and built it using `cmake --build build`.

The game launched successfully, the map window was displayed, and the validation command returned exit code 0.
