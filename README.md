# Snake

A classic Snake game for your terminal, written in C using ncurses.

![Snake Demo](https://github.com/user-attachments/assets/58d064d5-e430-41a5-92e7-e4dc2933e568)

## Building

```bash
make
```

## Playing

```bash
./snake
```

## Controls

| Key | Action |
|-----|--------|
| Arrow keys | Move |
| W A S D | Move |
| H J K L | Move (vim-style) |
| Q | Quit |
| R | Restart (after game over) |

## Rules

- Eat food (`*`) to grow and score points
- Don't hit the walls
- Don't run into yourself
- Each food is worth 10 points

## Requirements

- GCC
- ncurses library

On Debian/Ubuntu:
```bash
sudo apt install libncurses-dev
```

On macOS (usually pre-installed):
```bash
brew install ncurses
```
