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

- GCC compiler (C99 or later)
- SDL2 library
- CMake 3.10 or later (for building)
- Windows/Linux/macOS

## Installation & Building

### Windows with GCC

#### Option 1: Using MinGW-w64 with Chocolatey (Easiest)

1. **Install Chocolatey** (if not already installed)
   - Open PowerShell as Administrator
   - Run: `Set-ExecutionPolicy Bypass -Scope Process -Force; [System.Net.ServicePointManager]::SecurityProtocol = [System.Net.ServicePointManager]::SecurityProtocol -bor 3072; iex ((New-Object System.Net.WebClient).DownloadString('https://community.chocolatey.org/install.ps1'))`

2. **Install MinGW, CMake, and Git**
   ```powershell
   choco install mingw cmake git
   ```

3. **Install SDL2**
   ```powershell
   choco install sdl2
   ```

4. **Build the Project**
   ```bash
   mkdir build
   cd build
   cmake .. -G "MinGW Makefiles"
   cmake --build .
   ```

5. **Run the Game**
   ```bash
   pong.exe
   ```

#### Option 2: Manual MinGW Installation

1. **Download and Install MinGW-w64**
   - Visit [mingw-w64.org](https://www.mingw-w64.org/downloads/)
   - Download the installer and run it
   - Choose: Architecture: x86_64, Threads: posix, Exception: dwarf2
   - Install to `C:\mingw64` (or your preferred location)

2. **Add MinGW to PATH**
   - Right-click "This PC" → Properties → Advanced system settings
   - Click "Environment Variables"
   - Under System variables, click "Path" → Edit
   - Click "New" and add: `C:\mingw64\bin`
   - Click OK and restart your terminal

3. **Install CMake**
   - Download from [cmake.org](https://cmake.org/download/)
   - Run installer and add CMake to PATH

4. **Install SDL2**
   - Download SDL2 development library from [libsdl.org](https://www.libsdl.org/download-2.0.php)
   - Extract to `C:\SDL2`
   - Add SDL2 to PATH:
     - Add to Environment Variables: `C:\SDL2\bin`

5. **Build the Project**
   ```bash
   mkdir build
   cd build
   cmake .. -G "MinGW Makefiles" -DSDL2_DIR=C:\SDL2
   cmake --build .
   ```

6. **Run the Game**
   ```bash
   pong.exe
   ```

#### Option 3: Automated Build Script (Windows Batch)

Create a file named `build_windows.bat` in the project root:

```batch
@echo off
setlocal enabledelayedexpansion

echo Building Pong Game with GCC...
echo.

if not exist build (
    mkdir build
)

cd build

REM Run CMake with MinGW Makefiles
cmake .. -G "MinGW Makefiles"

REM Build the project
cmake --build .

cd ..

echo.
echo Build complete!
echo.
pause

start build\pong.exe
```

Double-click `build_windows.bat` to build and run automatically.

#### Option 4: Using WSL2 (Windows Subsystem for Linux)

If you prefer a Linux-like environment:

1. Install WSL2 and Ubuntu from Microsoft Store
2. Open Ubuntu terminal and run:
   ```bash
   sudo apt-get update
   sudo apt-get install libsdl2-dev cmake build-essential
   ```
3. Navigate to your project and build:
   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ./pong
   ```

### Linux (Ubuntu/Debian)

```bash
sudo apt-get install libsdl2-dev cmake build-essential
mkdir build
cd build
cmake ..
make
./pong
```

### Linux (Fedora/RHEL)

```bash
sudo dnf install SDL2-devel cmake gcc
mkdir build
cd build
cmake ..
make
./pong
```

### macOS (with Homebrew)

```bash
brew install sdl2 cmake gcc
mkdir build
cd build
cmake ..
make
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
- Supports High DPI displays

## Troubleshooting

### SDL2 not found
- Ensure SDL2 development library is installed
- On Windows with GCC, verify SDL2 is in PATH or specify: `cmake .. -DSDL2_DIR=C:\SDL2`
- On Linux: `sudo apt-get install libsdl2-dev`

### Build fails with "gcc not found"
- Install MinGW-w64 or GCC
- Verify GCC is in PATH: `gcc --version`
- Restart terminal after adding to PATH

### Build fails with "cmake not found"
- Install CMake from [cmake.org](https://cmake.org/download/)
- Add CMake to PATH and restart terminal

### Game window won't appear
- Ensure SDL2 runtime library is installed
- On Windows, SDL2.dll should be findable (in PATH or same directory as exe)
- Check that the build completed without errors

### Permission denied on Linux/macOS
- Make executable: `chmod +x pong`
- Then run: `./pong`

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
