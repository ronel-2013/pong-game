# Pong Game in C

A classic Pong game implementation in C using SDL2 graphics library with GCC compiler.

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

- GCC compiler (C99 or later)
- SDL2 development library
- GNU Make or CMake (optional)
- Windows/Linux/macOS

## Quick Start

### Windows with GCC

#### Method 1: Using GCC Directly (Simplest)

1. **Install MinGW-w64**
   - Download from [mingw-w64.org](https://www.mingw-w64.org/downloads/)
   - Install to `C:\mingw64`
   - Add `C:\mingw64\bin` to your PATH

2. **Install SDL2 Development Library**
   - Download SDL2-devel from [libsdl.org](https://www.libsdl.org/download-2.0.php)
   - Extract to `C:\SDL2`

3. **Compile and Run**
   ```bash
   gcc pong.c -o pong.exe -IC:\SDL2\include -LC:\SDL2\lib -lSDL2 -lm
   pong.exe
   ```

#### Method 2: Using Batch Script

Create `compile.bat`:

```batch
@echo off
REM Compile Pong game with GCC
gcc pong.c -o pong.exe -IC:\SDL2\include -LC:\SDL2\lib -lSDL2 -lm -Wall -O2

if %ERRORLEVEL% EQU 0 (
    echo Compilation successful!
    echo Running game...
    pong.exe
) else (
    echo Compilation failed!
    pause
)
```

Double-click `compile.bat` to compile and run.

#### Method 3: Using Makefile

Create `Makefile`:

```makefile
CC = gcc
CFLAGS = -Wall -O2 -IC:\SDL2\include
LDFLAGS = -LC:\SDL2\lib -lSDL2 -lm
TARGET = pong.exe
SRC = pong.c

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	del $(TARGET)

.PHONY: run clean
```

Then run:
```bash
make
make run
```

### Linux with GCC

#### Ubuntu/Debian

```bash
sudo apt-get update
sudo apt-get install build-essential libsdl2-dev

# Compile
gcc pong.c -o pong -lSDL2 -lm

# Run
./pong
```

#### Fedora/RHEL

```bash
sudo dnf install gcc SDL2-devel

# Compile
gcc pong.c -o pong -lSDL2 -lm

# Run
./pong
```

#### Arch Linux

```bash
sudo pacman -S base-devel sdl2

# Compile
gcc pong.c -o pong -lSDL2 -lm

# Run
./pong
```

### macOS with GCC

```bash
# Install GCC and SDL2 via Homebrew
brew install gcc sdl2

# Compile
gcc-13 pong.c -o pong -I/usr/local/include -L/usr/local/lib -lSDL2 -lm

# Run
./pong
```

## Compilation Options

### Basic Compilation
```bash
gcc pong.c -o pong -lSDL2 -lm
```

### With Warnings and Optimization
```bash
gcc pong.c -o pong -Wall -Wextra -O2 -lSDL2 -lm
```

### With Debug Information
```bash
gcc pong.c -o pong -g -Wall -lSDL2 -lm
```

### GCC Flags Explained
| Flag | Purpose |
|------|---------|
| `-o pong` | Output filename |
| `-Wall` | Show all warnings |
| `-Wextra` | Show extra warnings |
| `-O2` | Optimization level 2 |
| `-g` | Include debug symbols |
| `-lSDL2` | Link SDL2 library |
| `-lm` | Link math library |
| `-I/path` | Include directory for headers |
| `-L/path` | Library directory for linking |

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
- Supports High DPI displays

## Troubleshooting

### "gcc: command not found"
- GCC is not installed or not in PATH
- Install MinGW-w64 on Windows
- Install build-essential on Linux: `sudo apt-get install build-essential`
- Install GCC on macOS: `brew install gcc`

### "SDL2 not found"
- SDL2 development library not installed
- On Windows: Install SDL2-devel and ensure paths are correct
- On Linux: `sudo apt-get install libsdl2-dev`
- On macOS: `brew install sdl2`

### "undefined reference to `SDL_...`"
- SDL2 library not being linked
- Add `-lSDL2` flag to compilation command
- Check SDL2 library path with `-L/path/to/SDL2/lib`

### Compilation errors on Windows
- Verify MinGW-w64 is properly installed
- Check SDL2 header and library paths in compilation command
- Use forward slashes or double backslashes in paths

### Game window won't appear
- Ensure SDL2 runtime library is available
- On Windows, SDL2.dll must be findable (in PATH or same directory as exe)
- Try running from command prompt to see error messages

## Building with Make

If you prefer using Make:

1. Copy the Makefile provided in this repo
2. Adjust paths if needed for your system
3. Run: `make` to compile
4. Run: `make run` to play
5. Run: `make clean` to remove build artifacts

## Future Enhancements

- Font rendering for score display (SDL_ttf)
- Sound effects and music (SDL_mixer)
- Difficulty levels selection menu
- Two-player mode
- Ball trail effects
- Paddle customization

## License

MIT License - Feel free to use and modify this project

## Author

Created as a classic Pong game implementation demonstration
