# The Last Hand

A tower-defense card game written in **C++17** with **raylib**.

Enemies walk a fixed path. Your towers stand on fixed points along it, already placed. After every
wave you are dealt three cards and keep one: level a tower up, merge two, change a tower's type, or
buff your towers. After every level you pick a joker, a strong multiplier that lasts the whole run.
Clear every level of the run to win.

The game is built in the open. The repo ships a **skeleton**: data loading and validation, the
window, the map drawing and the function signatures. **The gameplay (enemies, towers, cards, waves,
loop, UI) is written by contributors**, one small issue at a time. All content (enemies, towers,
cards, jokers, waves, levels) is plain JSON.

> Status: early development. The skeleton builds and shows the map; nothing moves yet. Every
> `TODO(<track>)` in `src/` is a piece of the game still to be written. Issues list what to
> implement.

## Quick start

```bash
git clone https://github.com/opencodeiiita/TheLastHand.git the-last-hand
cd the-last-hand
cmake --build build
cmake -B build
./build/the_last_hand
```

Missing tools or libraries? See [INSTALLATION.md](INSTALLATION.md) (Arch, Ubuntu/Debian, macOS, Windows).

## MVP

- **Run:** an ordered list of levels (`data/runs`). Cards, jokers and coins carry over; lives and towers reset each level.
- **Level:** a path and fixed tower points. Each point has a starting tower named in the level file.
  Enemies spawn at the first point of the path and cost 1 life when they reach the end.
- **Before each wave:** a Ready pause; press **Start** when you are set.
- **After each wave:** pick 1 of 3 cards from the `wave` pool.
  - _level up_: one tower gains a level (max 3)
  - _merge_: two equal towers become one a level higher, with a chance of a permanent bonus
  - _change tower type_: a tower becomes another type, keeping its level
  - _buff_: multiply damage, range or fire rate for one tower type or all
- **After each level:** pick 1 of 3 cards from the `level_end` pool (jokers: run-long multipliers, such as
  "all towers deal +50% damage but shoot 20% slower"). You hold up to 5; a second copy of one does nothing.
- **Coins:** each kill pays the enemy's `coins` (times any coin multiplier). Coins are only stored for
  now; the shop is post-MVP.
- **Damage:** every tower deals one damage type. An enemy has flat `armor` and optional `resist` per type:
  `dealt = max(1, damage * (1 - resist) - armor)`.
- **Lose** when lives reach 0. **Win** by clearing the last level.

| Key                 | Does                                           |
| ------------------- | ---------------------------------------------- |
| click **Start**     | begin the next wave                            |
| `1` `2` `3` / click | pick a card, then click the towers it asks for |
| `R`                 | restart the run                                |
| `TAB`               | jump to the next level (testing)               |
| `F5`                | reload sprites from disk                       |

## Useful commands

```bash
./build/the_last_hand --validate                      # check every data file, no window
./build/the_last_hand --preview meadow                # watch enemies walk a level (up/down: enemy)
./build/the_last_hand --assets entries/sprites/<name> # try a sprite entry
./build/the_last_hand --seed 42                       # same seed = same card draws
ctest --test-dir build --output-on-failure            # runs --validate
```

## What is in the repo

```bash
the-last-hand/
├── src/                  # the game (C++)
│   ├── game_state.hpp    # the shared state: read this first
│   ├── *_system.hpp      # one header per track: the function signatures to implement
│   └── *.cpp             # mostly TODO stubs, one per track: this is where the work happens
├── data/                 # the content (JSON, one file per thing)
│   ├── enemies/
│   ├── towers/
│   ├── damage_types/
│   ├── cards/
│   ├── waves/
│   ├── levels/
│   └── runs/
├── examples/             # an annotated example of every kind of JSON file: copy one, change it
├── assets/               # sprites (enemy_<id>.png, tower_<id>.png)
└── entries/              # sprite and UI submissions, one folder per entrant
```

## Adding content

Copy a file from `examples/` into the matching `data/` folder, change it, and run
`./build/the_last_hand --validate`. It prints one readable line per problem. Every example starts with a
`_help` list that gives the allowed ranges. IDs use only `a-z`, `0-9`, `_` and `-`, and must be unique.
Put your GitHub name in `author`. No C++ is needed.

## Contributing

There are three kinds of issues, and **only maintainers create issues**. You take one by commenting on it.
Each issue says what to implement, its type and its deadline.

- **Open for all:** add an enemy, add a level. No claiming; send a PR.
- **Competitive:** sprites and UI/UX. Several entries, the best one wins.
- **First come, first served:** everything else, mostly one issue per code track.

Before you open a pull request:

1. `./build/the_last_hand --validate` prints no errors and `ctest` passes.
2. You changed only the files your issue names, and did not edit any header.
3. UI or gameplay changes come with a screenshot or short GIF.

## Resources

- raylib cheatsheet: <https://www.raylib.com/cheatsheet/cheatsheet.html>, plus raylib's own examples.
- Where to start in the code: `src/enemy.cpp` is the smallest piece, and `--preview` shows your work at once.

## Licence

[To be chosen by the maintainers.]
