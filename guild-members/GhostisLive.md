**Name**: Rwitabrato Hanpal

**Roll Number**: 10

**Favorite Book/Anime/Series/Game**: Haikyuu

**College Name**: Institute of Engineering and Managament, Kolkata

**Build report**:

**Status**: Works

**OS and version**: Ubuntu 22.04.5 LTS (X11 session, X.Org 12011000; AMD Radeon 780M, Mesa 23.2.1, OpenGL 4.2 core)

**Compiler and version**: g++ (Ubuntu 11.4.0-1ubuntu1~22.04.3) 11.4.0, CMake 3.22.1

**Problems with INSTALLATION.md** (steps that are wrong, missing or unclear, and what fixes them; write "none" if there were none):
- Step 1 (Ubuntu/Debian): `sudo apt install ...` failed with `404 Not Found` for `libasound2`, `libasound2-data` and `libasound2-dev` because the package index was stale. Running `sudo apt update` first fixed it; the guide should mention that.
- Step 1 does not say the install needs a re-run if it stops on a 404 (apt aborts the whole batch, so the other `-dev` packages are not installed either).
- Otherwise none: raylib 5.5 and nlohmann/json 3.11.3 were fetched and built automatically, `cmake --build build` succeeded, the map window opened, and `./build/the_last_hand --validate` printed no errors (`OK: 3 levels, 1 runs, 8 enemies, 3 towers, 3 damage types, 12 wave cards, 4 level-end cards, 3 wave sets valid`).