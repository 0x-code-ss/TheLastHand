**Name**: Utkarsh Kumar

**Roll Number**: BDI2026007

**Favorite Book/Anime/Series/Game**: Crime and Punishment (Dostoevsky) / Pokémon / Valorant

**College Name**: IIIT Allahabad

**Build report**:

**Status**: Works. The map window opens, `./build/the_last_hand --validate` prints `OK: 3 levels, 1 runs, 8 enemies, 3 towers, 3 damage types, 12 wave cards, 4 level-end cards, 3 wave sets valid`, and `ctest` passes (1/1).

**OS and version**: macOS 26.6.2 (Apple Silicon, arm64)

**Compiler and version**: AppleClang 21.0.0 (Xcode Command Line Tools), CMake 4.5.1 from Homebrew

**Problems with INSTALLATION.md** (steps that are wrong, missing or unclear, and what fixes them; write "none" if there were none):
- No step was wrong. The macOS steps (`xcode-select --install`, `brew install cmake`) were enough.
- The first `cmake -B build` took about 3 minutes with no progress output, because it downloads and configures raylib 5.5 and nlohmann/json. It would help to say "the first configure can take a few minutes".
- `git clone <repo-url>` could show the real URL: `git clone https://github.com/opencodeiiita/TheLastHand.git the-last-hand`.
