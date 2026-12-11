# 🃏 The Last Hand

**Build your towers. Play your cards. Survive the waves.**

A tower-defense card game built with **C++17** and **raylib**, where every wave is a new challenge and every card can change your strategy.

Enemies follow a fixed path. Your towers are already placed, but how you upgrade them is up to you. After every wave, you're dealt three cards. Pick one, make your move, and prepare for what's coming next.

- **Level up** a tower to make it stronger.
- **Merge** two identical towers into something more powerful.
- **Transform** a tower into a different type.
- **Buff** your towers and reshape your strategy.

Survive an entire level and you'll earn a **Joker** — a powerful, run-long multiplier that can turn an ordinary defence into an unstoppable machine.

Every choice matters. Every run is different.

**Can you play your last hand and survive?**

---

## 🚧 The game is being built. Join us!

The Last Hand is an open-source game built by contributors, one feature at a time.

Right now, the repository contains the foundation:
- A working project skeleton and game window.
- Map drawing and level preview.
- JSON data loading and validation.
- Function signatures and `TODO` markers showing where gameplay needs to be implemented.

**The fun part is still ahead.** Enemies, towers, cards, waves, game logic and UI are waiting to be built by the community.

Whether you enjoy C++, game mechanics, pixel art, or UI design, there's room to contribute.

## ⚡ Get started

```bash
git clone https://github.com/opencodeiiita/TheLastHand.git the-last-hand
cd the-last-hand

cmake -B build
cmake --build build

./build/the_last_hand
```

Need help setting things up? Check [INSTALLATION.md](INSTALLATION.md) for Arch, Ubuntu/Debian, macOS and Windows instructions.

## 🎮 How the game works

### 1. Defend the path

Each level has a path, fixed tower positions and starting towers. Enemies enter at the beginning and march towards the end.

Let one through, and you lose a life.

### 2. Survive the waves

Before every wave, you get a Ready pause. Take a breath, check your strategy, and hit **Start** when you're prepared.

### 3. Choose your card

After every wave, choose one of three cards from the wave card pool.

| Card type | What it does |
| --- | --- |
| ⬆️ Level Up | Increase one tower's level, up to level 3. |
| 🔀 Merge | Combine two identical towers into one of a higher level, with a chance of a permanent bonus. |
| 🔄 Transform | Change a tower's type while keeping its level. |
| 💥 Buff | Boost damage, range or fire rate for a tower type or all towers. |

### 4. Pick a Joker

Clear a level and choose one of three cards from the `level_end` pool.

These are **Jokers**: powerful multipliers that last for the entire run.

For example:

> All towers deal 50% more damage, but shoot 20% slower.

You can hold up to five Jokers. Picking a duplicate does nothing, so choose wisely!

### 5. Make it to the end

- **Coins:** Every kill rewards coins based on the enemy's `coins` value, multiplied by any coin bonus. Coins are stored for now; the shop is planned for after the MVP.
- **Damage:** Towers deal one damage type. Enemies have flat `armor` and optional resistance (`resist`) per damage type.

  ```cpp
  dealt = max(1, damage * (1 - resist) - armor);
  ```

- **Lose:** Your run ends when lives reach zero.
- **Win:** Clear the final level of the run.

## 🕹️ Controls

| Key / Action | What it does |
| --- | --- |
| Click **Start** | Begin the next wave. |
| `1`, `2`, `3` / Click | Select a card, then click the towers it asks for. |
| `R` | Restart the run. |
| `TAB` | Jump to the next level (testing). |
| `F5` | Reload sprites from disk. |

## 🧰 Developer tools

A few useful commands for testing your work:

```bash
# Validate all game data without opening a window
./build/the_last_hand --validate

# Preview a level and watch enemies follow its path
./build/the_last_hand --preview meadow

# Test a sprite entry
./build/the_last_hand --assets entries/sprites/<name>

# Use a fixed seed for repeatable card draws
./build/the_last_hand --seed 42

# Run the test suite
ctest --test-dir build --output-on-failure
```

## 📁 Explore the repository

Not sure where to begin? Here's the map:

```text
the-last-hand/
├── src/                  # The game: C++ code
│   ├── game_state.hpp    # Shared game state — start here!
│   ├── *_system.hpp      # Function signatures for each code track
│   └── *.cpp             # Implementation files and TODOs
├── data/                 # Game content in JSON
│   ├── enemies/
│   ├── towers/
│   ├── damage_types/
│   ├── cards/
│   ├── waves/
│   ├── levels/
│   └── runs/
├── examples/             # Annotated JSON examples
├── assets/               # Enemy and tower sprites
└── entries/              # Sprite and UI/UX submissions
```

## 🧩 Add your own content

Want to create an enemy, tower, card or level without touching C++?

It's easy:

1. Copy an example from `examples/`.
2. Put it in the matching folder under `data/`.
3. Change its properties and add your GitHub username to `author`.
4. Run the validator:

   ```bash
   ./build/the_last_hand --validate
   ```

The validator prints a readable line for every problem.

A few rules:
- Every example starts with a `_help` list explaining allowed values and ranges.
- IDs must be unique and use only `a-z`, `0-9`, `_` and `-`.
- Keep your JSON valid!

**No C++ required. Just bring your ideas.**

## 🤝 How to contribute

We keep contributions organised through maintainer-created issues. Find an issue that interests you, comment on it, and get started!

There are three types of contributions:

**🌱 Open for all**

Create enemies, levels and other content. No claiming needed — just send a PR!

**🏆 Competitive**

Sprites and UI/UX designs. Submit your entry and compete with other contributors. The best entry gets selected.

**⚡ First come, first served**

Most code tasks belong here. Comment on an issue to claim it before someone else does.

### Before submitting a PR

Make sure that:

1. `./build/the_last_hand --validate` reports no errors.
2. `ctest --test-dir build --output-on-failure` passes.
3. You only modify the files listed in your issue. **Do not edit headers.**
4. UI and gameplay changes include a screenshot or short GIF.

Small, focused PRs are easier to review and merge. Don't hesitate to ask maintainers if you're stuck!

## 📚 Resources

- [raylib cheatsheet](https://www.raylib.com/cheatsheet/cheatsheet.html)
- [raylib examples](https://www.raylib.com/examples.html)
- **New to the codebase?** Start with `src/enemy.cpp`.
- **Want to see something happen?** Run `--preview meadow` and watch your changes in action.

---

<p align="center">
  <strong>Made with C++, raylib, and a whole lot of cards. 🃏</strong>
  <br/>
  <em>One more wave. One more choice. One last hand.</em>
</p>
