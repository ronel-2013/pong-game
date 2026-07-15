# Pong Game in C

A classic Pong game implementation in C using SDL2 graphics library.

## Features

- **Player-controlled left paddle**: Use UP and DOWN arrow keys to move
- **AI-controlled right paddle**: Computer opponent with adjustable difficulty
- **Bouncing ball physics**: Ball bounces off walls and paddles with spin mechanics
- **Score tracking**: Real-time scoreboard display
- **Collision detection**: Accurate collision detection for paddles, walls, and goals
- **Smooth gameplay**: 60 FPS frame rate for smooth animation

## Controls

| Key | Action |
|-----|--------|
| **UP Arrow** | Move left paddle up |
| **DOWN Arrow** | Move left paddle down |
| **ESC** | Exit game |

## Requirements

- C99 or later compiler (gcc, clang, MSVC)
- SDL2 library
- CMake 3.10 or later (for building)
- Linux/macOS/Windows

## Installation

### Linux (Ubuntu/Debian)

```bash
sudo apt-get install libsdl2-dev cmake build-essential
```

### macOS (with Homebrew)

```bash
brew install sdl2 cmake
```

### Windows

1. Download SDL2 development library from [libsdl.org](https://www.libsdl.org/)
2. Install CMake from [cmake.org](https://cmake.org/)
3. Set up SDL2 in your environment or specify the path during CMake configuration

## Building

```bash
mkdir build
cd build
cmake ..
make
```

## Running

```bash
./pong
```

## Game Mechanics

### Scoring
- When the ball passes the opponent's paddle, you score a point
- First player to reach a target score wins (modify in code if needed)

### Ball Physics
- Ball bounces off top and bottom walls with angle preservation
- Ball spin increases based on where it hits the paddle
- Ball speed increases slightly with each paddle collision for difficulty progression

### AI Difficulty
- AI opponent adjusts paddle position based on ball location
- Difficulty can be adjusted by modifying `right_paddle.speed` in the code
- Current difficulty is moderate for casual play

## Code Structure

### Main Components

- **Paddle struct**: Stores position, dimensions, and speed
- **Ball struct**: Stores position, velocity, and radius
- **Game struct**: Contains game state (paddles, ball, scores)

### Key Functions

- `init_game()`: Initialize game state
- `handle_input()`: Process keyboard input
- `update_game()`: Update ball and paddle positions
- `handle_collisions()`: Detect and resolve collisions
- `render_game()`: Draw all game objects
- `reset_ball()`: Reset ball to center with random direction

## Customization

You can easily customize the game by modifying constants at the top of `pong.c`:

```c
#define SCREEN_WIDTH 1200      // Game window width
#define SCREEN_HEIGHT 600      // Game window height
#define FPS 60                  // Frames per second
```

## Performance

- Runs at 60 FPS for smooth gameplay
- Minimal CPU usage with efficient collision detection
- Low memory footprint

## Future Enhancements

- Font rendering for score display (SDL_ttf)
- Sound effects and music (SDL_mixer)
- Difficulty levels selection menu
- Two-player mode (mouse and keyboard)
- Ball trail effects
- Paddle customization

## License

MIT License - Feel free to use and modify this project

## Author

Created as a classic Pong game implementation demonstration
