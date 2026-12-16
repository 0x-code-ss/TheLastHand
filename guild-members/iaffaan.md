**Name**: Md Affan Ali

**Roll Number**: 2402841530042

**Favorite Book/Anime/Series/Game**: BGMI (game), All of Us Are Dead (series)

**College Name**: United Institute of Technology Naini Prayagraj

**Build report**:

**Status**: Works

**OS and version**: Windows 11 26H2 (build 26300)

**Compiler and version**: MinGW-w64 GCC 14.1.0 (x86_64, UCRT, POSIX)

**Problems with INSTALLATION.md**: Step 2 initially stopped at `cmake -B build` with `Failed to update submodules in:` for raylib. In my sandbox, Git's sh.exe reported `NtCreateDirectoryObject` with `0xC0000022`. I pointed CMake at local checkouts of raylib 5.5 and nlohmann/json v3.11.3 using `FETCHCONTENT_SOURCE_DIR_RAYLIB` and `FETCHCONTENT_SOURCE_DIR_JSON`. I used Ninja with MinGW-w64 first on PATH. No project files needed changing.

The game window initialized, `./build/the_last_hand --validate` reported all data valid, and `ctest --test-dir build --output-on-failure` passed 1/1 tests.
