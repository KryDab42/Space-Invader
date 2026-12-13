# Space-Invader

# Space Invader

A 2D arcade *Space Invader-esque* game written in C++ using the **SFML** graphics library.

## Features

- **Player Controls & Combat:** Move left and right (`A`/`D` or `Left`/`Right` arrow keys), fire upward projectiles with a cooldown timer (`Space`), and track health (`HP`) and score.
- **Enemy Waves & AI:** Enemies spawn in a grid formation, patrol horizontally, step downward upon hitting screen edges, and fire downward projectiles at randomized intervals.
- **Win / Lose & Level Progression:** Clearing all enemies triggers a victory screen with an option to start the next wave (`Enter`); losing all HP or letting enemies descend past the player triggers a game-over screen.
- **HUD & Background:** Displays live score, remaining HP, end-of-round messages, and a scaled background image over a custom font.

## Project Structure

- `main.cpp` — Entry point that instantiates and runs `Game`.
- `Object.h` / `Object.cpp` — Base entity class inheriting from `sf::RectangleShape` (position, dimensions, HP, movement, boundary clamping, hit handling, and rendering).
- `Player.h` / `Player.cpp` — Player entity managing movement speed, shot cooldown, upward missiles, and collision checks against enemy projectiles.
- `Enemy.h` / `Enemy.cpp` — Enemy entity handling horizontal/step-down movement patterns, randomized firing intervals, downward missiles, and collision checks with player missiles.
- `Missiles.h` — Projectile entity derived from `Object` supporting upward or downward vertical movement[cite: 2].
- `Game.h` / `Game.cpp` — Core game loop (`deltaTime` via `sf::Clock`), event/input polling, entity updates, collision/score/HP state management, level spawning, and rendering.

## Dependencies & Assets

- **C++ Standard Library** (`<optional>`, `<iostream>`, `<vector>`, `<algorithm>`, `<random>`)[cite: 1, 4].
- **SFML** (`SFML/Graphics.hpp`).
- **Expected Runtime Assets:**
  - `assets/arial.ttf` (loaded for `sf::Font`)
  - `assets/sky.jpg` (loaded for the background `sf::Texture`)

## Controls

| Key | Action |
| --- | --- |
| `A` / `Left Arrow` | Move left|
| `D` / `Right Arrow` | Move right |
| `Space` | Shoot|
| `Enter` | Start next level (on win screen) |