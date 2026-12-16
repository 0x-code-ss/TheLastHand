**Name**: Shashwat Kushwaha

**Roll Number**: 20253261

**Favorite Book/Anime/Series/Game**: Atomic habits/God of War

**College Name**: MNNIT , Allahabd

**Build report**:

**Status**: Does not work

**OS and version**: Ubuntu 24.04.5 LTS x86_64

**Compiler and version**: GCC 13.3.0

**Problems with INSTALLATION.md**:

The Installation section is missing a fallback or command for an environment where CMake is not already installed. On this machine, the documented build could not start because `cmake` was not found:

```text
/bin/bash: cmake: command not found
```

The failure occurred at `cmake -B build` (Step 2, Build). Install CMake before building, for example with `sudo apt install cmake` on Ubuntu/Debian.
