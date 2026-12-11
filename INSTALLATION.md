# Installation

You need a C++17 compiler, CMake (3.16+), git, and raylib. If raylib is not
installed, CMake downloads and builds raylib 5.5 for you (needs git and an
internet connection the first time). nlohmann/json is handled the same way.

## 1. Install the tools

### Arch Linux

```bash
sudo pacman -S --needed base-devel cmake git raylib nlohmann-json
```

With raylib and nlohmann-json installed, the build uses them and needs no
download.

### Ubuntu / Debian

```bash
sudo apt install build-essential cmake git libasound2-dev libx11-dev \
  libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev \
  libxcursor-dev libxinerama-dev
```

raylib itself is downloaded and built by CMake.

### macOS

```bash
xcode-select --install
brew install cmake
```

### Windows

Install **Visual Studio** (with the "Desktop development with C++" workload)
or **MinGW-w64**, plus **CMake** and **git**. Then use the commands below from
a "Developer PowerShell" (Visual Studio) or your MinGW shell.

## 2. Build

```bash
git clone <repo-url> the-last-hand
cd the-last-hand
cmake -B build
cmake --build build
```

(Visual Studio: add `--config Release` to the second command.)

## 3. Run

Run from the **project folder** (the game reads `data/` and `assets/` from the
current directory):

```bash
./build/the_last_hand
```

or `cmake --build build --target run`, which does the same from the right place.
On Windows with Visual Studio the program is `build\Release\the_last_hand.exe`.

## 4. Check that everything is fine

```bash
./build/the_last_hand --validate
ctest --test-dir build --output-on-failure
```

`--validate` checks all data files and needs no window; `ctest` runs it for you.

## Troubleshooting

| Problem                                              | Fix                                                                      |
| ---------------------------------------------------- | ------------------------------------------------------------------------ |
| `Could NOT find raylib` and no download happens      | install `git`, or install raylib from your package manager               |
| Fails while fetching raylib                          | no internet or a proxy; install raylib with your package manager instead |
| Link errors about X11, GL or `Xrandr` (Linux)        | install the packages listed for your distribution above                  |
| Window opens but the screen is black / `GLSL` errors | update your graphics driver; the game needs OpenGL 3.3                   |
| `Failed to load data` / nothing found                | run the game from the project folder, not from `build/`                  |
| Change in CMake files is ignored                     | delete `build/` and configure again                                      |
| Wayland issues on Linux                              | try `GDK_BACKEND=x11` or run under XWayland                              |

Still stuck? Check the discord (or ask the maintainers)
with your OS, the command you ran and the full error text.
