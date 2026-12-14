**Name**: Saurav Kumar Singh

**Roll Number**: sauravkrsingh19

**Favorite Book/Anime/Series/Game**: Frieren: Beyond Journey's End

**College Name**: KIIT

**Build report**:

**Status**: Works

**OS and version**: Ubuntu 24.04.5 LTS on WSL2 (kernel 6.6.87.2-microsoft-standard-WSL2), displayed through WSLg

**Compiler and version**: g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0, CMake 3.28.3, raylib 5.5 fetched and built by CMake

**Problems with INSTALLATION.md** (steps that are wrong, missing or unclear, and what fixes them; write "none" if there were none):
- The Ubuntu package list is correct and complete — installing exactly those  packages was enough.
- Minor tip, not an error: on WSL, cloning/building inside the Windows-mounted  drive is extremely slow. Building in the native Linux home directory () made raylib compile in minutes instead of crawling.
-  prints  and the game window launches and renders correctly.
