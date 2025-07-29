# Maze Maverick 🏰

Maze Maverick is a C++ console-based game that combines maze generation, solving, and gameplay with user statistics tracking. It features customizable mazes, pathfinding algorithms, and a competitive leaderboard system.

## Features ✨

- **Maze Generation**:
  - Easy mode: Simple random mazes with predefined ranges
  - Hard mode: Complex mazes with custom parameters (size, value ranges, blocks)
  
- **Gameplay**:
  - Navigate through mazes using WASD keys
  - Collect values to match the target sum at the exit
  - Step-limited challenges

- **Maze Solving**:
  - Automatic pathfinding algorithm
  - Visual solution output

- **User System**:
  - Player profiles with statistics
  - Game history tracking
  - Leaderboard with top players

- **Customization**:
  - Import/export custom mazes
  - Adjust maze difficulty parameters

## Installation 💻

1. **Prerequisites**:
   - C++ compiler (GCC, Clang, or MSVC)
   - CMake (optional, for building)
   - Windows OS (for `conio.h` compatibility)

2. **Compilation**:
   ```bash
   g++ main.cpp -o MazeMaverick -std=c++17
